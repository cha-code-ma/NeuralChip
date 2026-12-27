#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#include "structs_enums.h"

/*
    -the output is not the same as the output
*/
void * sigmoid(void *x, input_t type);
vec *sigmoid_v(vec *v);
vec *ReLU(vec *v);

vec *activation_function(vec *v, activation_t function);
vec *derivative_activation_function(vec *a, vec *z, activation_t function);
#endif