#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs_enums.h"
#include <stdarg.h>
#include <time.h>
float vec_mul(vec *v, vec *w) {
    if (!(v->row_vec == w->row_vec && v->length == w->length && v->length > 0)) return 0;

    float s = 0;
    for (int i = 0; i < v->length; i++) {
        s += v->value[i] * w->value[i];
    }
    return s;
}

vec * vector_init(int length, bool row_vector) {

    vec *v = malloc(sizeof(vec));

    if (!v) return NULL;

    v->value = malloc(sizeof(float) * length);

    if (!v->value) return NULL;

    v->length = length;
    v->row_vec = row_vector;

    return v;
}

vec *vec_init(int count, ...) {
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


bool vec_not_zero(vec v) {
    if (v.length == 0) return true;
    for (int i = 0; i < v.length; i++) {
        if (v.value[i] == 0.0f) {
            return true;
        }
    }
    return false;
}

vec *vec_rand(int length, bool row_vector) {
    //doe bij main: srand(unsigned)time(NULL))  for seed
    vec *vector = malloc(sizeof(vec));
    if (!vector) return NULL;
    vector->value = malloc(sizeof(float) * length);
    if (!vector->value) return NULL;
    float scale = 0.1f;
    for (int i = 0; i < length; i ++) {
        float u = ((float)rand() / ((float)RAND_MAX + 1.0f)) * scale;
        vector->value[i] = u - 0.05f;
    }

    vector->row_vec = row_vector;
    vector->length = length;
    return vector;

}

vec *vec_add(vec *v, vec *w) {

    if (!(v->length == w->length) && (v->row_vec == w->row_vec)) return NULL;
    vec *x = vector_init(v->length, v->row_vec); if(!x) return NULL;


    for (int i = 0; i < v->length; i++) {

        x->value[i] = v->value[i] + w->value[i];
    }

    return x;
}

vec *vec_sub(vec *v, vec *w) {
    if (v->length != w->length) return NULL;
    vec *x = vector_init(v->length, v->row_vec); if(!x) return NULL;
    for (int i = 0; i < v->length; i++) {
        x->value[i] = v->value[i] - w->value[i];
    }
    return x;
}

bool vec_resize(vec *v, int length) {
    float *temp = realloc(v->value, sizeof(float) * length);
    if (!v->value) return false;
    v->value = temp;
    return true;
}

vec *vec_element_wise_mul(vec *v, vec *w) {
    if (v->length != w->length) return NULL;
    vec *new_vec = vector_init(v->length, v->row_vec); if(!new_vec) return NULL;

    for (int i = 0; i < new_vec->length; i++) {
        new_vec->value[i] = v->value[i] * w->value[i];
    }
    return new_vec;
}

vec *vec_copy(vec *v) {
    if (!v) return NULL;

    vec *vec_new = vector_init(v->length, v->row_vec); if(!vec_new) return NULL;

    for (int i = 0; i < v->length; i++) {
        vec_new->value[i] = v->value[i];
    }

    return vec_new;
}

void vec_free(vec * v) {

    if (v) {

        if (!v->value) return;

        free(v->value);

        free(v);
    }


    

}

void vector_print(vec * v) {
    if (!v || !v->value) {
        printf("vector doesnt exist\n");
        return;
    }
    printf("vector: length = %d\n", v->length);
    printf("values\n");
    for (int i = 0; i < v->length; i++) {
        if (i % 10 == 9) {
            printf("\n");
        } else {
            printf("%f\t", v->value[i]);
        }
    }
}

float vec_min(vec *v) {
    float min;
    for (int i = 0; i < v->length; i++) {
        if (i ==0){min = v->value[i]; continue;}
        if (min > v->value[i]) {
            min = v->value[i];
        }
    }
    return min;

}

float vec_max(vec *v) {
    float max;
    for (int i = 0; i < v->length; i++) {
        if (i ==0){max = v->value[i]; continue;}
        if (max < v->value[i]) {
            max = v->value[i];
        }
    }
    return max;

}

void vec_transpose(vec *v) {
    v->row_vec = !(v->row_vec);
}
/*
    -copy. [start_index, end_index)
*/
vec *vec_slice(vec *v, int start_index, int end_index) {

    if(!(end_index > start_index)) return NULL;

    vec *copy = vector_init(end_index-start_index, v->row_vec); if(!copy) return NULL;

    for (int i = start_index; i <end_index; i++) {

        copy->value[i-start_index] = v->value[i];
    }

    return copy;
}

void vec_length(vec *v) {
    printf("vec length: %d\n", v->length);
}

float vec_sum(vec *v) {
    float sum = 0;
    for (int i = 0; i < v->length;i++) {
        sum += v->value[i];
    }
    return sum;
}

void vector_print_no_newline(vec * v) {
    if (!v || !v->value) {
        printf("vector doesnt exist\n");
        return;
    }

    for (int i = 0; i < v->length; i++) {
            printf("%.2f, ", v->value[i]);
    }
}

int max_string_length(const char* const *kolomnamen, int length) {
    int max_length = 0;
    for (int str = 0; str < length; str++) {
        if ((int)strlen(kolomnamen[str]) > max_length) {
            max_length = strlen(kolomnamen[str]);
        }
    }
    return max_length;
}