#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
typedef enum activation_t activation_t;
typedef struct vec vec;
typedef struct matrix matrix;
typedef struct neural_layer neural_layer;
typedef struct neural neural;


enum activation_t {
    ACT_SIGMOID
};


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
    matrix weights; // R^ (shape output_size X inputsize )
    float *bias; //length: output_size
    float *activation; //after activation function
    float *z; //sum of lineair combination
    int input_size;
    int ouput_size;

    activation_t activation_func;

};

struct neural {
    neural_layer *layers;
    int num_layers;
    int input_size;
    int output_size;
    float learning_rate;
};

