#ifndef MATRIX_H
#define MATRIX_H

#include "structs_enums.h"


/*
    input:
    -int count means amount of rows.
    - ...: means the rows (arrays), but they have to be malloced beforehand (no heap)
*/
matrix *matrix_init(int count, ...);

matrix *matrix_init_identity(int dimension);

matrix *matrix_init_random(int amount_rows, int amount_columns);

/*
    -gives new vector pointer
*/
vec *mul_matrix_vec(matrix *m, vec *vector);
/*
    -gives new vector pointer
*/
vec *mul_vec_matrix(vec *vector, matrix *m);
/*
    -valid dimension: m->columncount == n->row_length
*/
matrix *mul_matrix_matrix(matrix *m, matrix *n);

#endif