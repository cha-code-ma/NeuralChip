#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct vec vec;
typedef struct matrix matrix;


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