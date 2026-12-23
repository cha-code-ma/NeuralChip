#ifndef NEURAL_NETWORK_H
#define NEURAL_NETWORK_H
#include "structs_enums.h"

void neural_guess(neural *network, matrix *features);
/*
    -first matrix pointer: the output of the model
    -second matrix pointer: the real target associated with the (original) datapoint.
*/
matrix **forward_propergation_matrix(neural *network, matrix *features_target);


vec *init_delta_l(int size,vec*output, vec*targets, vec*output_layer_before);
vec *calc_derivative_activation(neural_layer *layer_L);

void back_propergation(neural *network, matrix *features_target);

neural *neural_init(int num_layers, int input_size, int output_size, int hidden_layer_width,
                    float learning_rate, char**feautures_names, char**targets_names);




#endif