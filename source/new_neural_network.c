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

    vec *current_input = vec_copy(input);

    vec *current_z;
    vec *current_activation; //after non-lineair function
    matrix *current_weights;
    neural_layer *current_layer;
    for (int i = 0; i < network->num_layers; i++) {

        current_layer = network->layers[i];
        current_weights = current_layer->weights;


        current_z = mul_matrix_vec(current_weights, current_input); if(!current_z) return NULL;

        vec *pointwise_sum = vec_add(current_z, current_layer->bias); if (!pointwise_sum) return NULL;

        vec_free(current_z);
        current_z = pointwise_sum;
        current_activation = activation_function(current_z, current_layer->activation_func); if(!current_activation) return NULL;

        current_layer->activation = current_activation;
        current_layer->z = current_z;



        free(current_input);

        current_input = vec_copy(current_activation);

    }

    return current_input;
}
/*
    -lossfunctuion = 0.5*||y-r||^2
*/
vec *calculate_loss(vec *output, vec *target) {
    vec *l = vector_init(output->length, output->row_vec); if(!l) return NULL;
    for (int i = 0; i < l->length; i++) {
        l->value[i] = (output->value[i] - target->value[i]); //2?
    }
    return l;
}

/*
    -num_layers of network minimal 2
    - input, target has to be columns.
*/
void backward_propagation(neural *network, vec *input, vec *target) {


    vec *output = forward_propagation(network, input); if(!output) return;
    vec *loss = calculate_loss(output, target);

    neural_layer *later_layer;
    neural_layer *current_layer = network->layers[network->num_layers-1];
    neural_layer *before_layer = network->layers[network->num_layers-2];
    vec *derivative_act_func = derivative_activation_function(current_layer->activation, current_layer->z, current_layer->activation_func);
    if (!derivative_act_func) return;

    vec *delta_L = vec_element_wise_mul(derivative_act_func, loss); if(!delta_L) return;

    vec *delta_L_plus_1;
    matrix *next_layer_weights_transpose;
    matrix *current_weight_matrix;
    float learning_rate = network->learning_rate;


    vec *layer_before_activation = vec_copy(before_layer->activation); if(!layer_before_activation) return;
    vec_transpose(layer_before_activation);
    matrix *w_output_gradient = matrix_from_vec_mul_vec(delta_L, layer_before_activation);
    matrix *temp =matrix_sub_matrix_elementwise(current_layer->weights, w_output_gradient, learning_rate);
    if (!temp) return;

    free_matrix(current_layer->weights);
    current_layer->weights = temp;
    vec_free(layer_before_activation);
    for (int i = network->num_layers-2; i >=0; i--) {

        current_layer = network->layers[i];
        later_layer = network->layers[i+1];
        if (i == 0) {
            layer_before_activation = input;

        } else {
            layer_before_activation = before_layer->activation;
            before_layer = network->layers[i-1];

        }
        delta_L_plus_1 = vec_copy(delta_L);
        vec_free(delta_L);
        next_layer_weights_transpose = matrix_transpose(later_layer->weights); if(!next_layer_weights_transpose) return;
        delta_L = mul_matrix_vec(next_layer_weights_transpose, delta_L_plus_1); if(!delta_L) return;
        vec *temp = vec_element_wise_mul(delta_L, derivative_activation_function(current_layer->activation, current_layer->z, current_layer->activation_func));
        if (!temp) return ;
        vec_free(delta_L);
        delta_L = temp;


        current_weight_matrix = current_layer->weights;
        for (int j = 0; j < current_weight_matrix->row_length; j++) {
            for (int k = 0; k < current_weight_matrix->column_length; k++) {
                current_weight_matrix->value[i][k] -= learning_rate*delta_L->value[i]* layer_before_activation->value[k];
            }
        }
        for (int w = 0; w < current_layer->bias->length; w++) {
            current_layer->bias->value[w] -= learning_rate* delta_L->value[i];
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

    vec_transpose(*sample); vec_transpose(*input);

    *target = vec_slice(*sample, network->input_size, network->input_size + network->output_size); if(!target) return false;

    return true;
}

/*
    samples in row, features left, targets right, ordered (up to down)
*/
void train(neural *network, matrix *features_targets, int repitision) {
    vec *sample = NULL;
    vec *input = NULL;
    vec *target = NULL;

    for (int k = 0; k <repitision; k++) {
        for (int i = 0; i< features_targets->row_length; i++) {

            bool check = split_data(network, features_targets, &sample, &input, &target, i); if(!check) return;


            backward_propagation(network, input, target);
        }
    }
}



neural_layer *neural_layer_init(int input_size, int output_size, activation_t act_func) {
    neural_layer *layer = malloc(sizeof(neural_layer)); if (!layer) return NULL;
    layer->activation = NULL;
    layer->weights = matrix_init_random(input_size, output_size);


    layer->activation_func = act_func;

    layer->bias = vec_rand(input_size, false);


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
        if (i == 0) layer[i] = neural_layer_init(hidden_layer_width, input_size, act_func);
        else if (i == num_layers -1) layer[i] = neural_layer_init(output_size, hidden_layer_width, ACT_SIGMOID);
        else layer[i] = neural_layer_init(hidden_layer_width, hidden_layer_width, act_func);
    }
    network->layers = layer;
    return network;

}

void print_result(neural *network, matrix *input, vec** outputs, int show, int char_width, float **max_min) {
    float *max = max_min[0];
    float *min = max_min[1];

    int w = char_width; //width of how the input/output columns are shown in terminal (chars)
    int amount_rows = 0;
    if (show > 0) amount_rows = show;
    else amount_rows = input->row_length;
    printf("\nprinting the results:\n");

    for (int l = 0; l < network->input_size; l++) {
        printf("%-*s", w,network->features_name[l]);

    }

    printf("||");
    for (int j = 0; j < network->output_size; j++) {
        printf("%-*s", w,network->targets_name[j]);

    }
    printf("\n");
    for (int i = 0; i < w*(network->input_size + network->output_size); i++) {
        printf("=");
    }
    printf("\n");
    for (int j = 0; j < amount_rows; j++) {
        for (int l = 0; l < network->input_size; l++) {
            printf("%-*.2f", w, roundf(100*input->value[j][l])/100 );

        }
        printf("||");
        for (int k = 0; k < network->output_size; k++) {
            printf("\t");
            int index = network->input_size+k;
            printf("%-*.2f", w,  outputs[j]->value[k]*(max[index] - min[index]) - min[index]);

        }
        printf("\n");
    }


}
/*
    show decides amount of samples shown
    show = -1 means all
*/
void neural_guess(neural *network, matrix *features, int show, int char_width, float **max_min) {


    vec **outputs = calloc(features->row_length, sizeof(vec *)); if(!outputs) return;
    vec *output;
    vec *feature;
    
    for (int i = 0; i < features->row_length; i++) {

        feature = matrix_take_row(features, i); if(!feature) return;

        output = forward_propagation(network, feature); if(!output) return;


        outputs[i] = vec_copy(output); if(!outputs[i]) return;

        vec_free(output);

        //vec_free(feature);



    }

    print_result(network, features, outputs, show, char_width, max_min);

}

void print_weights(neural *network) {
    neural_layer **layers = network->layers;

    for (int i = 0; i < network->num_layers; i++) {
        printf("layer %d weights:\n", i);
        matrix_print(layers[i]->weights);
    }
}

float **matrix_normalize_features(matrix *m, bool hardcoded, float devide, int amount_feautures) {
    float *x_max = malloc(sizeof(float) * amount_feautures); if (!x_max) return NULL;
    float *x_min = malloc(sizeof(float) * amount_feautures); if (!x_min) return NULL;
    for (int i = 0; i < amount_feautures; i++) {
        if (hardcoded) {
            for (int j = 0; j < m->row_length; j++) {
                m->value[j][i] /= devide;
            }
        } else {
            vec *feature = matrix_take_column(m, i); if(!feature) return NULL;
            x_max[i] = vec_max(feature);
            x_min[i] = vec_min(feature);
            for (int j = 0; j < m->row_length; j++) {

                m->value[j][i] = (m->value[j][i]- x_min[i])/ (x_max[i] - x_min[i]);
            }
        }

    }
    float **x = malloc(sizeof(float *) *2); if(!x) return NULL;
    x[0] = x_max;
    x[1] = x_min;
    return x;
}
/*
    features/targets each column
    left feature, right targets
    features, targets are output
*/
bool matrix_split_features_targets(matrix *m, int amount_features, matrix **features, matrix **target) {
    *features = matrix_slice_column(m, 0, amount_features); if(!features) return false;
    *target = matrix_slice_column(m, amount_features, m->column_length); if(!target) return false;
    return true;

}

void print_loss(neural *network, matrix *matrix_data, int show_rows) {
    float total_loss = 0;
    matrix *features;
    matrix *targets;
    int amount_rows = 0;
    if (show_rows > 0) amount_rows = show_rows;
    else amount_rows = matrix_data->row_length;
    matrix_split_features_targets(matrix_data, network->input_size, &features, &targets);

    for (int i = 0; i < amount_rows; i++) {

        vec *sample = matrix_take_row(features, i); if(!sample) return;

        vec_transpose(sample);

        vec *guess = forward_propagation(network, sample); if(!guess) return;

        vec *real_target = matrix_take_row(targets, i);


        vec* loss_v = vec_sub(real_target, guess); if(!loss_v) return;

        vec *temptemp = vec_copy(loss_v); if(!temptemp) return;

        vec *temp = vec_element_wise_mul(loss_v, temptemp); if(!temp) return;

        float loss = vec_sum(temp);

        printf("loss on sample %d: %.2f. (GUESS:", i, loss);
        vector_print_no_newline(guess);
        printf("REAL:");
        vector_print_no_newline(real_target);
        printf(")\n");
        total_loss += loss;
        vec_free(loss_v);
        vec_free(temp);
        vec_free(guess);
        vec_free(real_target);
    }
    free_matrix(features);
    free_matrix(targets);
    printf("total loss: %f\n", total_loss);
}