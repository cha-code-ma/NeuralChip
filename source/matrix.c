#include <stdio.h>
#include <stdlib.h>
#include "structs_enums.h"
#include <stdarg.h>
#include <time.h>

void free_array(float **array, int row_length) {
    for (int i = 0; i< row_length; i++) {
        free(array[i]);
    }
    free(array);
}

float **init_array(int row_count, int column_count) {

    float **array = malloc(sizeof(float *) * column_count);
    if (!array) return NULL;
    for (int i = 0; i < column_count; i++) {
        array[i] = calloc(1, sizeof(float) * row_count);
        if (!array[i]) return NULL;

    }
    return array;
}

matrix *new_matrix(int row_length, int column_length) {
    matrix *m = malloc(sizeof(matrix));
    if (!m) return NULL;
    m->column_length = column_length;
    m->row_length = row_length;
    m->value = init_array(row_length, column_length);
    if (!m->value) return NULL;
    return m;
}

matrix *matrix_init(int count, int width, ...) {
    matrix *m = calloc(1, sizeof(matrix));
    if (!m) return NULL;

    float **array = malloc(sizeof(float *) * count);
    if (!array) return NULL;

    int column_length;
    va_list args;
    va_start(args, width);
    for (int i = 0; i < count; i++) {

        array[i] = (float *)va_arg(args, float *);
        if (i == 0) {
            column_length = width;
        } else {
            if (column_length != width) {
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
    m->value = array;
    m->column_length = amount_rows;
    m->row_length = amount_columns;
    return m;
}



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
    if (!(m->column_length == n->row_length)) return NULL;
    matrix *new = malloc(sizeof(matrix));
    if (!new) return NULL;
    float **array = malloc(sizeof(float *) * m->row_length);
    if(!array) return NULL;

    float sum;
    for (int i = 0; i < m->row_length; i++) {
        array[i] = malloc(sizeof(float) * n->column_length);
        if (!array[i]) return NULL;

    }

    for (int i = 0; i < m->row_length; i++)

    for (int k = 0; k < n->row_length; k++)

    for (int i = 0; i < m->row_length; i++) {

            for (int j = 0; j < n->column_length; j++) {

                sum = 0;
                for (int k = 0; k < m->column_length; k++) {

                    sum += m->value[i][k] * n->value[k][j];
                }
                array[i][j] = sum;
            }
    }
    new->value = array;
    new->column_length = n->column_length;
    new->row_length = m->row_length;
    printf("mulmatrix success\n");
    return new;
}

vec *matrix_take_column(matrix *m, int index) {
    vec *v = malloc(sizeof(vec));
    if (!v) return NULL;
    int column_l = m->column_length;
    float * array = malloc(sizeof(float) * column_l);
    if (!array) return NULL;
    for (int i = 0; i < column_l; i++) {
        v->value[i] = m->value[i][index];
    }
    v->value = array;
    v->length = column_l;
    v->row_vec = false;
    return v;
}

vec *matrix_take_row(matrix *m, int index) {
    vec *v = malloc(sizeof(vec));
    if (!v) return NULL;
    int row_l = m->row_length;
    float * array = malloc(sizeof(float) * row_l);
    if (!array) return NULL;
    for (int i = 0; i < row_l; i++) {
        v->value[i] = m->value[index][i];
    }
    v->value = array;
    v->length = row_l;
    v->row_vec = true;
    return v;
}

matrix *matrix_slice_column(matrix *m, int start_index, int end_index) {
    matrix *output = malloc(sizeof(matrix));
    if (!output) return NULL;
    int column_l = m->column_length;
    int row_l = m->row_length;
    if (start_index >= column_l || end_index > column_l || start_index >= end_index) return NULL;
    float **array = init_array(column_l, end_index - start_index+1);
    if (!array) return NULL;
    output->value = array;
    output->column_length = end_index - start_index+1;
    output->row_length = row_l;
    return output;
}

matrix *matrix_slice_row(matrix *m, int start_index, int end_index) {
    matrix *output = malloc(sizeof(matrix));
    if (!output) return NULL;
    int column_l = m->column_length;
    int row_l = m->row_length;
    if (start_index >= row_l || end_index > row_l || start_index >= end_index) return NULL;
    float **array = init_array(end_index- start_index, column_l);
    if (!array) return NULL;
    output->value = array;
    output->column_length = column_l;
    output->row_length = end_index- start_index;
    return output;
}

matrix *matrix_transpose(matrix *m) {
    int column_l = m->column_length;
    int row_l = m->row_length;
    float **new_array = init_array(column_l, row_l);
    if (!new_array) return NULL;

    float **old_array = m->value;
    for (int i = 0; i < column_l; i++) {
        for (int j = 0; j < row_l; j++) {
            new_array[i][j] = old_array[j][i];
        }
    }
    free_array(old_array, m->row_length);
    m->value = new_array;
    m->row_length = column_l;
    m->column_length = row_l;
    return m;
}

matrix *add_bias(matrix *m, vec* bias) {

    if (m->column_length != bias->length || bias->row_vec == true) return NULL;
    for (int i = 0; i < m->column_length; i++) {
        for (int j = 0; j < 2; j++) {
            m->value[j][i] += bias->value[j];
        }
    }
    printf("biass added");
    return m;
}

matrix *copy_matrix(matrix *m) {
    matrix *m_new = new_matrix(m->row_length, m->column_length);
    if (!m_new) return NULL;
    m_new->value = init_array(m->row_length, m->column_length);
    if (!m_new->value) return NULL;
    for (int i = 0; i < m->row_length; i++) {
        for (int j = 0; j < m->column_length; j++) {
            m_new->value[i][j] = m->value[i][j];
        }
    }
    m_new->row_length = m->row_length;
    m_new->column_length = m->column_length;
    return m_new;
}

void free_matrix(matrix *m) {
    if (!m) return;
    for (int i = 0; i < m->row_length; i++) {
        free(m->value[i]);
    }
    free(m->value);
    free(m);
}

void matrix_print(matrix *m) {
    if (!m|| !m->value) {
        printf("matrix doesnt exist");
        return;
    }
    printf("matrix:\nrows=%d \t columns=%d\n", m->row_length, m->column_length);
    for (int i = 0; i < m->row_length; i++) {
        for (int j = 0; j < m->column_length; j++) {
            printf("%f\t", m->value[i][j]);
        }
        printf("\n");
    }
    
}