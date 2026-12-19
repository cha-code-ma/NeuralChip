#include "structs_enums.h"
#include <stdarg.h>
#include "martix.h"
#include "functions.h"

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

matrix *forward_propergation_matrix(neural *network, matrix *features_target) {
    matrix *features = matrix_slice_column(features_target, 0, features_target->column_length - 1);
    features = matrix_transpose(features); //asuming features were in columns.
    for (int i = 0; i < network->num_layers; i++) {
        neural_layer * layer = network->layers[i];
        layer->z = add_bias(mul_matrix_matrix(layer->weights, features), layer->bias);
        layer->activation = sigmoid(layer->z, two_D_array);
        if (!layer->activation) return NULL;

    }
}


void back_propergation(neural *network, float *x, float *target, int length) {

    for (int i = 0; i < length; i++) {
    }
}




