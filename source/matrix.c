#include <stdio.h>
#include <stdlib.h>
#include "structs_enums.h"
#include <stdarg.h>
#include <time.h>
/*
    input:
    -int count means amount of rows.
    - ...: means the rows (arrays), but they have to be malloced beforehand (no heap)
*/
matrix *matrix_init(int count, ...) {
    matrix *m = calloc(1, sizeof(matrix));
    if (!m) return NULL;

    float **array = malloc(sizeof(float *) * count);
    if (!array) return NULL;

    int column_length;
    va_list args;
    va_start(args, count);
    for (int i = 0; i < count; i++) {

        array[i] = (float *)va_arg(args, float *);
        if (i == 0) {
            column_length = len(array[i]);
        } else {
            if (column_length != len(array[i])) {
                return NULL;
            }
        }
    }
    va_end(args);
    m->value = array;
    m->column_length = column_length;
    m->row_length = count;
    return m;
}

matrix *matrix_init_identity(int dimension) {
    matrix *m = calloc(1, sizeof(matrix));
    if (!m) return NULL;

    float **array = malloc(sizeof(float *) * dimension);
    if (!array) return NULL;

    for (int i = 0; i < dimension; i++) {
        array[i] = calloc(1, sizeof(float) *dimension);
        if (!array[i]) return NULL;
        array[i][i] = 1;
    }
    m->value = array;
    m->column_length = dimension;
    m->row_length = dimension;
    return m;
}

matrix *matrix_init_random(int amount_rows, int amount_columns) {
    matrix *m = calloc(1, sizeof(matrix));
    if (!m) return NULL;

    float **array = malloc(sizeof(float *) * amount_rows);
    if (!array) return NULL;

    for (int i = 0; i < amount_rows; i++) {
        array[i] = calloc(1, sizeof(float) *amount_columns);
        if (!array[i]) return NULL;
        for (int j = 0; j < amount_columns; j++) {
            array[i][j] = (rand() % 8) - 4;
        }

    }
    m->column_length = amount_rows;
    m->row_length = amount_columns;
    return m;
}

/*
    -gives new vector pointer
*/
vec *mul_matrix_vec(matrix *m, vec *vector) {
    if (m->column_length != vector->length && vector->row_vec == true) return NULL;
    vec *v = calloc(1, sizeof(vec));
    if (!v) return NULL;
    v->value = malloc(sizeof(float) * m->row_length);
    if (!v->value) return NULL;

    float sum = 0;
    for (int i = 0; i < m->row_length; i++) {
        sum = 0;
        for (int j = 0; j < m->column_length; j++) {
            sum += m->value[i][j] * vector->value[j];
        }
        v->value[i] = sum;
    }
    v->length = m->row_length;
    v->row_vec = false;
    return v;
}

/*
    -gives new vector pointer
*/
vec *mul_vec_matrix(vec *vector, matrix *m) {
    if (m->column_length != vector->length && vector->row_vec == false) return NULL;
    vec *v = calloc(1, sizeof(vec));
    if (!v) return NULL;
    v->value = malloc(sizeof(float) * m->column_length);
    if (!v->value) return NULL;

    float sum = 0;
    for (int i = 0; i < m->column_length; i++) {
        sum = 0;
        for (int j = 0; j < m->row_length; j++) {
            sum += m->value[i][j] * vector->value[j];
        }
        v->value[i] = sum;
    }
    v->length = m->column_length;
    v->row_vec = true;
    return v;
}

matrix *mul_matrix_matrix(matrix *m, matrix *n) {

}