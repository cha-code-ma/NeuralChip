#include "structs_enums.h"
#include <stdarg.h>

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
void back_propergation(neural *network, float *x, float *target, int length) {

    for (int i = 0; i < length; i++) {
        loss = 2*()
    }
}

matrix *forward_propergation(neural *network, matrix *features_target) {

}



