#include "structs_enums.h"
#include <stdarg.h>
#include "martix.h"
#include "functions.h"
#include "vector.h"
vec *neural_prediction(int count, ...) {
    vec *vector = calloc(1, sizeof(vec));
    if (!vector) return NULL;

    float *array = malloc(sizeof(float) * count);
    if (!array) {
        return NULL;
    }
    va_list args;
    va_start(args, count);
    for (int i = 0; i < count; i++) {
        array[i] = (float)va_arg(args, double);
    }
    va_end(args);
    vector->value = array;
    return vector;
}
/*
    -first matrix pointer: the output of the model
    -second matrix pointer: the real target associated with the (original) datapoint.
*/
matrix **forward_propergation_matrix(neural *network, matrix *features_target) {
    matrix *features = matrix_slice_column(features_target, 0, features_target->column_length - 2);
    features = matrix_transpose(features); //asuming features were in columns.
    matrix *next_input = features;
    for (int i = 0; i < network->num_layers; i++) {
        neural_layer * layer = network->layers[i];

        layer->z = add_bias(mul_matrix_matrix(layer->weights, next_input), layer->bias);
        layer->activation = sigmoid(layer->z, two_D_array);
        if (!layer->activation) return NULL;
        free_matrix(next_input);
        next_input = copy_matrix(layer->activation);
    }
    matrix **matrices = malloc(sizeof(matrix *) * 2);
    if (!matrices) return NULL;
    matrices[0] = next_input;
    matrices[1] = matrix_slice_column(features_target,  features_target->column_length -1,  features_target->column_length - 1 );
    return matrices;
}
//elke kolom is een waarde?

vec *init_delta_l(int size,vec*output, vec*targets, vec*output_layer_before) {
    if(!output || !targets || !output_layer_before) return NULL;
    vec *delta_j = vector_init(size, false); if (!delta_j) return NULL;
    delta_j = vec_sub( matrix_take_column(output, 0), matrix_take_column(targets, 0));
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
        float *bias = current_layer->bias;
        vec *activation;
        if (i == 0) {
            activation = matrix_take_column(features_target, 0);
        } else {
            neural_layer *prev_layer = network->layers[i-1]; // for gradeint descent
            activation = matrix_take_column(prev_layer->activation, 0);
        }
        for (int j = 0; j < current_layer->ouput_size; j++) { //output index
            for (int k = 0; k < current_layer->input_size; k++) { // iinput index
                w_matrix->value[j][k] -= learning_rate*delta_l_new->value[j]*activation->value[k];
            }
            bias[j] -= learning_rate*delta_l_new->value[j];

        }
        vec_free(detla_l);
        detla_l = delta_l_new;

    }
}




