#ifndef NEW_NEURAL_NETWORK_H
#define NEW_NEURAL_NETWORK_H

#include "structs_enums.h"
/*
    -same matrix.
    
    -hardcode=true means all features gets the same normalisation
    -amount_features counts from left to right
    
    normalizes each feature (column) so the sigmoid will not be saturated 
    (high (activation?) values saturate the sigmoid function), which causes the deriviative of it:
    to be close to zero, so stalling the ability to learn.
*/

vec *forward_propagation(neural *network, vec *input);

void backward_propagation(neural *network, vec *input, vec *target);

void train(neural *network, matrix *features_targets, int repitision);

void neural_guess(neural *network, matrix *features, int show, int char_width, float **max_min);

neural *neural_init(int num_layers, int input_size, int output_size, int hidden_layer_width,
                    float learning_rate, char**feautures_names, char**targets_names, activation_t act_func);

void print_weights(neural *network);

float **matrix_normalize_features(matrix *m, bool hardcoded, float devide, int amount_feautures, float **max_min);

void print_loss(neural *network, matrix *matrix_data, int show_rows);













#endif