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

        matrix *m = (matrix *)x;
        matrix *m_new = new_matrix(m->row_length, m->column_length);
        if (!m_new) return NULL;

        for (int i = 0; i < m->row_length; i++) {
            for (int j = 0; j < m->column_length; j++) {
                m_new->value[i][j] = func_sigmoid(m->value[i][j]);
            }
        }

        return m_new;
    }
    return NULL;

}
vec *sigmoid_v(vec *v) {
    vec *w = vector_init(v->length, v->row_vec); if(!w) return NULL;
    for (int i = 0; i < v->length; i++) {
        w->value[i] = func_sigmoid(v->value[i]);
    }
    return w;
}
/*
-input is activation! of curreny layer l

*/
vec *derivative_sigmoid_v(vec *a) {
    vec *w = vector_init(a->length, a->row_vec); if(!w) return NULL;
    for (int i = 0; i < w->length; i++) {
        w->value[i] = a->value[i] * (1-a->value[i]);
    }
    return w;
}

vec *ReLU(vec *v) {
    vec *w = vector_init(v->length, v->row_vec); if(!w) return NULL;
    for (int i = 0; i < v->length; i++) {
        float x = 0;
        if (v->value[i] > 0) {
            w->value[i] = v->value[i];
        } else {
            w->value[i] = 0.0f;
        }

    }

    return w;
}


vec *derivative_ReLU(vec *v) {
    vec *w = vector_init(v->length, v->row_vec); if(!w) return NULL;
    for (int i = 0; i < v->length; i++) {
        float x = 0;
        if (v->value[i] > 0) {
            w->value[i] = 1.0f;
        } else {
            w->value[i] = 0.0f;
        }

    }

    return w;
}


vec *activation_function(vec *v, activation_t function) {
    switch (function) {
        case ACT_SIGMOID:
            return sigmoid_v(v);
            break;
        case ACT_ReLU:
            return ReLU(v);
            break;
    }
}
/*
    input is activation (after activation function numbers) voor sigmoid,
    input is Z voor ReLU

    So one is of the vectors may be NULL
*/
vec *derivative_activation_function(vec *a, vec *z, activation_t function) {
    switch (function) {
        case ACT_SIGMOID:
            return derivative_sigmoid_v(a);
            break;
        case ACT_ReLU:
            return derivative_ReLU(z);
            break;
    }
}