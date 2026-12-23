#include <stdio.h>
#include <stdlib.h>
#include "structs_enums.h"
#include <stdarg.h>
#include <time.h>
#include <math.h>
#include "vector.h"
#include "matrix.h"
float func_sigmoid(float x) {
    return 1/ (1 + exp(-x));
}

void *sigmoid(void *x, input_t type) {
    switch (type) {
    case scalair:
        float *out = malloc(sizeof(float));
        if (!out) return NULL;
        *out = func_sigmoid(*(float *)x);
        return out;

    case vector:
        vec *v = (vec *)x;
        vec *v_new = malloc(sizeof(vec));
        if (!v_new) return NULL;
        v_new->value = malloc(sizeof(float) * v->length);
        if (!v_new->value) return NULL;

        for (int i = 0; i < v->length; i++) {
            v_new->value[i] = func_sigmoid(v->value[i]);
        }
        return v_new;

    case two_D_array:
        printf("start sigmoid");
        matrix *m = (matrix *)x;
        matrix *m_new = new_matrix(m->row_length, m->column_length);
        if (!m_new) return NULL;
        matrix_print(m);
        for (int i = 0; i < m->row_length; i++) {
            for (int j = 0; j < m->column_length; j++) {
                m_new->value[i][j] = func_sigmoid(m->value[i][j]);
            }
        }
        matrix_print(m_new);
        return m_new;
    }
    return NULL;

}