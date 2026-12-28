#include <stdio.h>
#include <stdlib.h>
#include "structs_enums.h"
#include <stdarg.h>
#include <time.h>
#include "vector.h"
#include <math.h>

void matrix_dimensions(matrix *m) {
    printf("dimensions: %d x %d\n", m->row_length, m->column_length);
}


void free_array(float **array, int row_length) {
    for (int i = 0; i< row_length; i++) {
        free(array[i]);
    }
    free(array);
}

float **init_array(int row_count, int column_count) {
    float **array = malloc(sizeof(float *) * row_count);
    if (!array) return NULL;
    for (int i = 0; i < row_count; i++) {
        array[i] = calloc(1, sizeof(float) * column_count);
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
    float scale = sqrtf(6.0f /( amount_columns));      // of sqrtf(2.0f/input_size) voor ReLU
    matrix *m = calloc(1, sizeof(matrix));
    if (!m) return NULL;

    float **array = malloc(sizeof(float *) * amount_rows);
    if (!array) return NULL;

    for (int i = 0; i < amount_rows; i++) {
        // betere uniform in [0,1):

        array[i] = calloc(amount_columns , sizeof(float));
        if (!array[i]) return NULL;
        for (int j = 0; j < amount_columns; j++) {
            float u = (float)rand() / ((float)RAND_MAX + 1.0f);

            array[i][j] = (u -0.5f) * 2.0f * scale;
        }

    }
    m->value = array;
    m->row_length = amount_rows;
    m->column_length = amount_columns;
    return m;
}



vec *mul_matrix_vec(matrix *m, vec *vector) {
    //matrix_dimensions(m);
    //vec_length(vector);
    if (m->column_length != vector->length) return NULL;
    
    vec *v = vector_init(m->row_length, false);
    for (int i = 0; i < m->row_length; i++) {
        float sum = 0;

        for (int j = 0; j < m->column_length; j++) {

            sum += m->value[i][j] * vector->value[j];
        }

    v->value[i] = sum;
    }
    return v;
}


vec *mul_vec_matrix(vec *vector, matrix *m) {
    if (m->column_length != vector->length && vector->row_vec == false) return NULL;
    vec *v = calloc(1, sizeof(vec));
    if (!v) return NULL;
    v->value = malloc(sizeof(float) * m->column_length);
    if (!v->value) return NULL;

    float sum = 0;
    for (int i = 0; i < m->row_length; i++) {
        sum = 0;
        for (int j = 0; j < m->row_length; j++) {
            sum += m->value[i][j] * vector->value[i];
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

    return new;
}

vec *matrix_take_column(matrix *m, int index) {
    if (index < 0 || index >= m->column_length) return NULL;
    vec *v = vector_init(m->row_length, false);
    if (!v) return NULL;
    for (int i = 0; i < m->row_length; i++) {
        v->value[i] = m->value[i][index];
    }
    return v;
}
vec *matrix_take_row(matrix *m, int index) {
    if (index < 0 || index >= m->row_length) return NULL;
    vec *v = vector_init(m->column_length, true);
    if (!v) return NULL;
    for (int i = 0; i < m->column_length; i++) {
        v->value[i] = m->value[index][i];
    }
    return v;
}

matrix *matrix_slice_column(matrix *m, int start_index, int end_index) {
    if (start_index < 0 || end_index > m->column_length || start_index >= end_index) return NULL;
    int new_cols = end_index - start_index;
    matrix *output = malloc(sizeof(matrix));
    if (!output) return NULL;
    output->value = init_array(m->row_length, new_cols);
    if (!output->value) { free(output); return NULL; }
    for (int i = 0; i < m->row_length; i++) {
        for (int j = 0; j < new_cols; j++) {
            output->value[i][j] = m->value[i][start_index + j];
        }
    }
    output->row_length = m->row_length;
    output->column_length = new_cols;
    return output;
}

matrix *matrix_slice_row(matrix *m, int start_index, int end_index) {
    if (start_index < 0 || end_index > m->row_length || start_index >= end_index) return NULL;
    int new_rows = end_index - start_index;
    matrix *output = malloc(sizeof(matrix));
    if (!output) return NULL;
    output->value = init_array(new_rows, m->column_length);
    if (!output->value) { free(output); return NULL; }
    for (int i = 0; i < new_rows; i++) {
        for (int j = 0; j < m->column_length; j++) {
            output->value[i][j] = m->value[start_index + i][j];
        }
    }
    output->row_length = new_rows;
    output->column_length = m->column_length;
    return output;
}


matrix *matrix_transpose(matrix *m) {
    matrix *out = new_matrix(m->column_length, m->row_length);
    if (!out) return NULL;
    for (int i = 0; i < m->row_length; i++) {
        for (int j = 0; j < m->column_length; j++) {
            out->value[j][i] = m->value[i][j];
        }
    }
    return out;
}

matrix *add_bias(matrix *m, vec* bias) {

    if (m->column_length != bias->length || bias->row_vec == true) return NULL;
    for (int i = 0; i < m->row_length; i++) {
        for (int j = 0; j < m->column_length; j++) {
            m->value[i][j] += bias->value[i];
        }
    }

    return m;
}

matrix *copy_matrix(matrix *m) {
    matrix *m_new = new_matrix(m->row_length, m->column_length);
    if (!m_new) return NULL;
    for (int i = 0; i < m->row_length; i++) {
        for (int j = 0; j < m->column_length; j++) {
            m_new->value[i][j] = m->value[i][j];
        }
    }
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


matrix *matrix_from_vec_mul_vec(vec *v, vec *w) {
    matrix *m = new_matrix(v->length, w->length); if(!m) return NULL;
    for (int i = 0; i <v->length; i++) {
        for (int j = 0; j < w->length; j++) {
            m->value[i][j] = v->value[i]* w->value[j];
        }
    }
    return m;
}
matrix *matrix_sub_matrix_elementwise(matrix *m, matrix *n, float learning_rate) {
    matrix *m_new = new_matrix(m->row_length, m->column_length); if(!m_new) return NULL;
    for (int i = 0; i <m_new->row_length; i++) {
        for (int j = 0; j < m_new->column_length; j++) {
            m_new->value[i][j] = m->value[i][j] - learning_rate*n->value[i][j];
        }
    }
    return m_new;
}

