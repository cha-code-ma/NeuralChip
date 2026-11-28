#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct vec vec;








struct vec {
    float *value;
    int length;
    bool row_vec;
};