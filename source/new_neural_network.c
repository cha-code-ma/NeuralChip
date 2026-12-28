#include <stdio.h>
#include "structs_enums.h"
#include "matrix.h"
#include "vector.h"
#include "functions.h"
#include "math.h"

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

/*
    -input is in COLUMN
*/
vec *forward_propagation(neural *network, vec *input) {
    printf("forward prop\n");
    vec *current_input = vec_copy(input);
    printf("vec copy\n");
    vec *current_z;
    vec *current_activation; //after non-lineair function
    matrix *current_weights;
    neural_layer *current_layer;
    for (int i = 0; i < network->num_layers; i++) {
        printf("forward_loop: %d\n", i);
        current_layer = network->layers[i];
        current_weights = current_layer->weights;
        printf("-1\n");
        printf("%p\n", current_weights);
        printf("%p\n", current_input);
        printf("%p\n",current_weights->value);
        printf("%p\n", current_input->value);
       
        current_z = mul_matrix_vec(current_weights, current_input); if(!current_z) return NULL;
        printf("0\n");
        vec *pointwise_sum = vec_add(current_z, current_layer->bias); if (!pointwise_sum) return NULL;
        printf("1\n");
        vec_free(current_z);
        current_z = pointwise_sum;
        current_activation = activation_function(current_z, current_layer->activation_func); if(!current_activation) return NULL;
        printf("2\n");
        current_layer->activation = current_activation;
        current_layer->z = current_z;
        printf("3\n");
        free(current_input);
        printf("4\n");
        current_input = vec_copy(current_activation);
    }
    printf("done forward\n");
    return current_input;
}
/*
    -lossfunctuion = 0.5*||y-r||^2
*/
vec *calculate_loss(vec *output, vec *target) {
    vec *l = vector_init(output->length, output->row_vec); if(!l) return NULL;
    for (int i = 0; i < l->length; i++) {
        l->value[i] = powf(0.5*(output->value[i] - target->value[i]), 1); //2?
    }
    return l;
}

/*
    -num_layers of network minimal 2
    - input, target has to be columns.
*/
void backward_propagation(neural *network, vec *input, vec *target) {
    printf("start back\n");

    vec *output = forward_propagation(network, input); if(!output) return;
    vec *loss = calculate_loss(output, target);
    printf("1\n");
    neural_layer *later_layer;
    neural_layer *current_layer = network->layers[network->num_layers-1];
    neural_layer *before_layer = network->layers[network->num_layers-2];
    vec *derivative_act_func = derivative_activation_function(current_layer->activation, current_layer->z, current_layer->activation_func);
    if (!derivative_act_func) return;
    printf("2\n");
    vec *delta_L = vec_element_wise_mul(derivative_act_func, loss); if(!delta_L) return;
    printf("3\n");
    vec *delta_L_plus_1;
    matrix *next_layer_weights_transpose;
    matrix *current_weight_matrix;
    float learning_rate = network->learning_rate;
    printf("4\n");

    vec *layer_before_activation = vec_copy(before_layer->activation); if(!layer_before_activation) return;
    vec_transpose(layer_before_activation);
    matrix *w_output_gradient = matrix_from_vec_mul_vec(delta_L, layer_before_activation);
    matrix *temp =matrix_sub_matrix_elementwise(current_layer->weights, w_output_gradient, learning_rate);
    if (!temp) return;
    printf("5\n");
    free_matrix(current_layer->weights);
    current_layer->weights = temp;
    vec_free(layer_before_activation);
    for (int i = network->num_layers-2; i >=0; i--) {
        printf("start back loop\n");
        if (i == 0) {
            current_layer = network->layers[i];
            later_layer = network->layers[i+1];
            layer_before_activation = input;
            next_layer_weights_transpose = matrix_transpose(later_layer->weights); if(!next_layer_weights_transpose) return;
            delta_L = mul_matrix_vec(next_layer_weights_transpose, delta_L_plus_1); if(!delta_L) return;
            vec *temp = vec_element_wise_mul(delta_L, derivative_activation_function(current_layer->activation, current_layer->z, current_layer->activation_func));
            if (!temp) return;
            vec_free(delta_L);
            delta_L = temp;
            current_weight_matrix = current_layer->weights;
        for (int j = 0; j < current_weight_matrix->row_length; j++) {
            for (int k = 0; k < current_weight_matrix->column_length; k++) {
                current_weight_matrix->value[i][j] -= learning_rate*delta_L->value[i]* layer_before_activation->value[j];
            }
        }
            continue;
        }
        delta_L_plus_1 = vec_copy(delta_L);
        vec_free(delta_L);
        current_layer = network->layers[i];
        before_layer = network->layers[i-1];
        later_layer = network->layers[i+1];
        layer_before_activation = before_layer->activation;
        next_layer_weights_transpose = matrix_transpose(later_layer->weights); if(!next_layer_weights_transpose) return;
        delta_L = mul_matrix_vec(next_layer_weights_transpose, delta_L_plus_1); if(!delta_L) return;
        vec *temp = vec_element_wise_mul(delta_L, derivative_activation_function(current_layer->activation, current_layer->z, current_layer->activation_func));
        if (!temp) return ;
        vec_free(delta_L);
        delta_L = temp;
        current_weight_matrix = current_layer->weights;
        for (int j = 0; j < current_weight_matrix->row_length; j++) {
            for (int k = 0; k < current_weight_matrix->column_length; k++) {
                current_weight_matrix->value[i][j] -= learning_rate*delta_L->value[i]* layer_before_activation->value[j];
            }
        }

    }
    if (delta_L) vec_free(delta_L);
    if (delta_L_plus_1) vec_free(delta_L_plus_1);
}
/*
    dus als je een pointer wil terug wil hebben, maak een COPY van de pointer zelfs!
*/
bool split_data(neural*network, matrix *features_targets, vec **sample, vec** input, vec **target, int i) {
    *sample = matrix_take_row(features_targets, i); if(!sample) return false;
    *input = vec_slice(*sample, 0, network->input_size); if(!input) return false;
    printf("vec_slice %p\n", input);
    vec_transpose(*sample); vec_transpose(*input);
    *target = vec_slice(*sample, network->input_size, network->input_size + network->output_size); if(!target) return false;
    printf("split\n");
    return true;
}

/*
    samples in row, features left, targets right, ordered (up to down)
*/
void train(neural *network, matrix *features_targets, int repitision) {
    vec *sample = NULL;
    vec *input = NULL;
    vec *target = NULL;
    printf("start train\n");
    for (int k = 0; k <repitision; k++) {
        for (int i = 0; i< features_targets->row_length; i++) {
            bool check = split_data(network, features_targets, &sample, &input, &target, i); if(!check) return;
            printf("is input valid? %p\n", input);
            
            backward_propagation(network, input, target);
        }
    }
}



neural_layer *neural_layer_init(int input_size, int output_size, activation_t act_func) {
    neural_layer *layer = malloc(sizeof(neural_layer)); if (!layer) return NULL;
    layer->activation = NULL;
    layer->weights = matrix_init_random(input_size, output_size);


    layer->activation_func = act_func;

    layer->bias = vec_rand(output_size, false);


    layer->input_size = input_size;
    layer->output_size = output_size;
    layer->z = NULL;
    return layer;
}


/*
    -you have to malloc feauure/target names first.

*/
neural *neural_init(int num_layers, int input_size, int output_size, int hidden_layer_width,
                    float learning_rate, char**feautures_names, char**targets_names, activation_t act_func) {
    neural *network = malloc(sizeof(neural)); if(!network) return NULL;
    network->features_name = feautures_names;
    network->targets_name = targets_names;
    network->input_size = input_size;
    network->output_size = output_size;
    network->learning_rate = learning_rate;
    network->num_layers = num_layers;

    neural_layer **layer = malloc(sizeof(neural_layer*)*num_layers); if(!layer) return NULL;
    for (int i = 0; i < num_layers; i++) {
        if (i == 0) layer[i] = neural_layer_init(input_size, hidden_layer_width, act_func);
        else if (i == num_layers -1) layer[i] = neural_layer_init(hidden_layer_width, output_size, ACT_SIGMOID);
        else layer[i] = neural_layer_init(hidden_layer_width, hidden_layer_width, act_func);
    }
    network->layers = layer;
    return network;

}

void print_result(neural *network, matrix *input, vec** outputs) {
    int w = 16; //width of how the input/output columns are shown in terminal (chars)
    printf("\nprinting the results:\n");
    for (int l = 0; l < network->input_size; l++) {
        printf("%-*s", w,network->features_name[l]);

    }

    printf("||");
    for (int j = 0; j < network->output_size; j++) {
        printf("%-*s", w,network->targets_name[j]);

    }
    printf("\n");
    for (int i = 0; i < w*(network->input_size * network->output_size); i++) {
        printf("=");
    }
    printf("\n");
    for (int j = 0; j < input->column_length; j++) {
        for (int l = 0; l < network->input_size; l++) {
            printf("%-*.2f", w, roundf(100*input->value[j][l])/100 );

        }
        printf("||");
        for (int k = 0; k < network->output_size; k++) {

            printf("%-*.2f", w,  roundf(100*outputs[j]->value[k])/100);

        }
        printf("\n");
    }


}
void neural_guess(neural *network, matrix *features) {
    printf("guess\n");
    printf("length column: %d\n", features->column_length);
    vec **outputs = calloc(features->column_length, sizeof(vec *)); if(!outputs) return;
    vec *output;
    vec *feature;
    printf("no outputs?\n");
    for (int i = 0; i < features->column_length; i++) {
        feature = matrix_take_row(features, i); if(!feature) return;

        output = forward_propagation(network, feature); if(!output) return;
        printf("done prop\n");

        outputs[i] = vec_copy(output); if(!outputs[i]) return;
        printf("done\n");
        vec_free(output);
        printf("1\n");
        printf("%p\n", feature->value);
        //vec_free(feature);
        printf("2\n");

        printf("loop\n");
    }
    printf("gonna pring\n");
    print_result(network, features, outputs);

}

void print_weights(neural *network) {
    neural_layer **layers = network->layers;

    for (int i = 0; i < network->num_layers; i++) {
        printf("layer %d weights:\n", i);
        matrix_print(layers[i]->weights);
    }
}

void matrix_normalize_features(matrix *m, bool hardcoded, float devide, int amount_feautures) {
    float x_max = 100;
    float x_min = 0;
    for (int i = 0; i < amount_feautures; i++) {
        if (hardcoded) {
            for (int j = 0; j < m->row_length; j++) {
                m->value[j][i] /= devide;
            }
        } else {
            vec *feature = matrix_take_column(m, i); if(!feature) return;
            x_max = vec_max(feature);
            x_min = vec_min(feature);
            for (int j = 0; j < m->row_length; j++) {

                m->value[j][i] = (m->value[j][i]- x_min)/ (x_max - x_min);
            }
        }

    }
}
