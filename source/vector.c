#include <stdio.h>
#include <stdlib.h>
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
    printf("vec_rand\n");
    for (int i = 0; i < length; i ++) {
        vector->value[i] = (float)((rand() % 8) - 4);
        printf("%f\n", vector->value[i]);
    }
    printf("ECHTE WAAARDEN: %f\n",vector->value[0]);
    printf("ECHTE WAAARDEN: %f\n",vector->value[1]);
    vector->row_vec = row_vector;
    return vector;

}

vec *vec_add(vec *v, vec *w) {
    if (!(v->length == w->length) && (v->row_vec == w->row_vec)) return NULL;
    vec *x = malloc(sizeof(vec));
    if (!x) return NULL;
    x->row_vec = v->row_vec;
    x->length = v->length + w->length;
    for (int i = 0; i < v->length; i++) {
        x->value[i] = v->value[i] + w->value[i];
    }
    return x;
}

vec *vec_sub(vec *v, vec *w) {
    if (!(v->length == w->length) && (v->row_vec == w->row_vec)) return NULL;
    vec *x = malloc(sizeof(vec));
    if (!x) return NULL;
    x->row_vec = v->row_vec;
    x->length = v->length + w->length;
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
    if (!(v->row_vec != true && w->row_vec == false && v->length == w->length && v->length > 0)) return 0;

    vec *new_vec = vector_init(v->length, v->row_vec); if(!new_vec) return NULL;

    for (int i = 0; i < new_vec->length; i++) {
        new_vec->value[i] = v->value[i] * w->value[i];
    }
    return new_vec;
}

vec *vec_copy(vec *v) {
    vec *vec_new = vector_init(v->length, v->row_vec); if(!vec_new) return NULL;
    for (int i = 0; i < v->length; i++) {
        vec_new->value[i] = v->value[i];
    }
    return vec_new;
}

void vec_free(vec * v) {
    free(v->value);
    free(v);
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

