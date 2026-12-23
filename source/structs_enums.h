#ifndef STRUCTS_ENUMS_H
#define STRUCTS_ENUMS_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


typedef enum  {
    scalair,
    vector,
    two_D_array
}input_t;

typedef enum  {
    ACT_SIGMOID
}activation_t;


typedef struct vec vec;
typedef struct matrix matrix;
typedef struct neural_layer neural_layer;
typedef struct neural neural;



struct vec {
    float *value;
    int length;
    bool row_vec;
};

struct matrix {
    float **value;
    int row_length;
    int column_length;
};

struct neural_layer {
    matrix *weights; // R^ (shape output_size X inputsize )
    vec *bias; //length: output_size
    matrix *activation; //after activation function
    matrix *z; //sum of lineair combination
    int input_size;
    int output_size;

    activation_t activation_func;

};

struct neural {
    neural_layer **layers;
    int num_layers;
    int input_size;
    int output_size;
    float learning_rate;
    char **features_name; //length == input_size
    char **targets_name; // length == output_size
};

#endif