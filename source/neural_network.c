#include "structs_enums.h"
#include <stdarg.h>
#include "matrix.h"
#include "functions.h"
#include "vector.h"
#include <math.h>

/*
    -import to note, is that in the matrix featues_target, some columns are linked to a certain feature,
    while others columns are linked to targets.

    If we have x targets, then:

    And say this matrix *M* is a R^{N x M} matrix is. in the first 0...M-x columns are all the features
    are stored. and in the last *x* columns are the targets in stored.

    -This means that each ROW is a certain sample, a training sample or a sample that you could use
    to test the neural network.
    These rules apply to the functions forward_propergation_matrix() and backward_propergation()

    -neural_guess can be used to guess the target of a matrix which ONLY contains feautures
    Where each row coresponds to a sample you want the feature of.


*/




void neural_guess(neural *network, matrix *features) {
    printf("guess\n");
    matrix *features_copy =copy_matrix(matrix_transpose(features)); //asuming features were in columns.
    matrix *next_input = features_copy;
    for (int i = 0; i < network->num_layers; i++) {
        printf("in layer\n");
        neural_layer * layer = network->layers[i];
        printf("this\n");
        if(layer->z) {free_matrix(layer->z);}
        printf("before bias\n");
        printf("layer->weights = %p\n", layer->weights);
        matrix_print(layer->weights);
        vector_print(layer->bias);
        layer->z = add_bias(mul_matrix_matrix(layer->weights, next_input), layer->bias);
        printf("after bias\n");
        matrix_print(layer->z);
        layer->activation = sigmoid(layer->z, two_D_array);
        printf("sigmoid is fine\n");
        if (!layer->activation) return;
        free_matrix(next_input);
        next_input = copy_matrix(layer->activation); //each column is a sample
    }
    printf("printing the output\n");
    for (int l = 0; l < network->input_size; l++) {
        printf("%s",network->features_name[l]);
        printf("\t");
    }
    for (int j = 0; j < network->output_size; j++) {
        printf("%s",network->targets_name[j]);
        printf("\t");
    }
    printf("\n");
    for (int j = 0; j < next_input->column_length; j++) {
        for (int l = 0; l < network->input_size; l++) {
            printf("%f", roundf(100*features->value[j][l])/100 );
            printf("\t");
        }
        for (int k = 0; k < next_input->row_length; k++) {

            printf("%f", roundf(100*next_input->value[k][j])/100);
            printf("\t");
        }
        printf("\n");
    }

}
/*
    -first matrix pointer: the output of the model
    -second matrix pointer: the real target associated with the (original) datapoint.
*/
matrix **forward_propergation_matrix(neural *network, matrix *features_target) {
    matrix *features = matrix_slice_column(features_target, 0, features_target->column_length - 1 - network->output_size);
    features = matrix_transpose(features); //asuming features were in columns.
    matrix *next_input = features;
    for (int i = 0; i < network->num_layers; i++) {
        neural_layer * layer = network->layers[i];
        if (layer->z){free_matrix(layer->z);}
        layer->z = add_bias(mul_matrix_matrix(layer->weights, next_input), layer->bias);
        layer->activation = sigmoid(layer->z, two_D_array);
        if (!layer->activation) return NULL;
        free_matrix(next_input);
        next_input = copy_matrix(layer->activation);
    }
    matrix **matrices = malloc(sizeof(matrix *) * 2);
    if (!matrices) return NULL;
    matrices[0] = next_input;
    matrices[1] = matrix_slice_column(features_target,  features_target->column_length -1 - network->output_size,  features_target->column_length - 1 );
    return matrices;
}
//elke kolom is een waarde?

vec *init_delta_l(int size,vec*output, vec*targets, vec*output_layer_before) {
    if(!output || !targets || !output_layer_before) return NULL;
    vec *delta_j = vector_init(size, false); if (!delta_j) return NULL;
    delta_j = vec_sub( output, targets);
    for (int i = 0; i < delta_j->length; i++) {
        float a = output_layer_before->value[i];
        delta_j->value[i] = 2*delta_j->value[i]*a*(1-a);
    }
    return delta_j;
}
vec *calc_derivative_activation(neural_layer *layer_L) {
    vec* der_act = matrix_take_column(layer_L->activation, 0);
    if (!der_act) return NULL;

    vec * temp = vec_copy(der_act); if(!temp) return NULL;
    for (int i = 0; i < temp->length; i++) {
        temp->value[i] = 1-temp->value[i];
    }
    vec *temp2 = vec_element_wise_mul(der_act, temp);
    vec_free(temp);
    vec_free(der_act);
    return temp2;
}


void back_propergation(neural *network, matrix *features_target) {

    matrix **matrices = forward_propergation_matrix(network, features_target);

    matrix *estimated_output = matrices[0];
    matrix *targets = matrices[1];

    vec * detla_l = init_delta_l(network->output_size,
                                matrix_take_column(estimated_output, 0),
                                matrix_take_column(targets, 0),
                                matrix_take_column(network->layers[network->num_layers-1]->activation, 0));
    vec * delta_l_new = vector_init(network->output_size, false); if(!delta_l_new) return;
    for (int i = network->num_layers-2; i >= 0; i--) {
        neural_layer *current_layer = network->layers[i];
        neural_layer *before_layer = network->layers[i+1]; //from right to left. for the W matrix


        if(!vec_resize(delta_l_new, before_layer->input_size)) return;
        matrix *w_transpose = matrix_transpose(copy_matrix(before_layer->weights)); if(!w_transpose) return;
        delta_l_new = mul_matrix_vec(w_transpose, detla_l);
        vec *derivative_activation = calc_derivative_activation(current_layer);

        delta_l_new = vec_element_wise_mul(delta_l_new, derivative_activation);
        matrix *w_matrix = current_layer->weights;
        float learning_rate = network->learning_rate;
        vec *bias = current_layer->bias;
        vec *activation;
        if (i == 0) {
            activation = matrix_take_column(features_target, 0);
        } else {
            neural_layer *prev_layer = network->layers[i-1]; // for gradeint descent
            activation = matrix_take_column(prev_layer->activation, 0);
        }
        for (int j = 0; j < current_layer->output_size; j++) { //output index
            for (int k = 0; k < current_layer->input_size; k++) { // iinput index
                w_matrix->value[j][k] -= learning_rate*delta_l_new->value[j]*activation->value[k];
            }
            bias->value[j] -= learning_rate*delta_l_new->value[j];

        }
        vec_free(detla_l);
        detla_l = delta_l_new;

    }
}



neural_layer *neural_layer_init(int input_size, int output_size) {
    neural_layer *layer = malloc(sizeof(neural_layer)); if (!layer) return NULL;
    layer->activation = NULL;
    layer->weights = matrix_init_random(input_size, output_size);
    printf("Does weights exist in initialisation:\n");
    matrix_print(layer->weights);
    layer->activation_func = ACT_SIGMOID;
    printf("output_size: %d", output_size);
    layer->bias = vec_rand(output_size, false);
    vector_print(layer->bias);
    layer->input_size = input_size;
    layer->output_size = output_size;
    layer->z = NULL;
    return layer;
}

/*
    -you have to malloc feauure/target names first.

*/
neural *neural_init(int num_layers, int input_size, int output_size, int hidden_layer_width,
                    float learning_rate, char**feautures_names, char**targets_names) {
    neural *network = malloc(sizeof(neural)); if(!network) return NULL;
    network->features_name = feautures_names;
    network->targets_name = targets_names;
    network->input_size = input_size;
    network->output_size = output_size;
    network->learning_rate = learning_rate;
    network->num_layers = num_layers;
    neural_layer **layer = malloc(sizeof(neural_layer*)*num_layers); if(!layer) return NULL;
    for (int i = 0; i < num_layers; i++) {
        if (i == 0) layer[i] = neural_layer_init(input_size, hidden_layer_width);
        else if (i == num_layers -1) layer[i] = neural_layer_init(hidden_layer_width, output_size);
        else layer[i] = neural_layer_init(hidden_layer_width, hidden_layer_width);
    }
    network->layers = layer;
    return network;

}