#ifndef MATRIX_H
#define MATRIX_H

#include "structs_enums.h"


void matrix_dimensions(matrix *m);

/*
    input:
    -int count means amount of rows.
    - ...: means the rows (arrays), but they have to be malloced beforehand (no heap)
*/
matrix *matrix_init(int count, int width, ...);

matrix *new_matrix(int row_length, int column_length);

matrix *matrix_init_identity(int dimension);

matrix *matrix_init_random(int amount_rows, int amount_columns);

/*
    -gives new vector pointer
    -new vector
*/
vec *mul_matrix_vec(matrix *m, vec *vector);
/*
    -gives new vector pointer
    -new vector
*/
vec *mul_vec_matrix(vec *vector, matrix *m);
/*
    -valid dimension: m->columncount == n->row_length
    -new matrix
*/
matrix *mul_matrix_matrix(matrix *m, matrix *n);


/*
    -works like python's,  copy
*/
vec *matrix_take_column(matrix *m, int index);
/*
    -works like python's,  copy
*/
vec *matrix_take_row(matrix *m, int index);
/*
    -works like python's,  copy, [start_index, end_index)
*/
matrix *matrix_slice_column(matrix *m, int start_index, int end_index);
/*
    -works like python's,  copy
*/
matrix *matrix_slice_row(matrix *m, int start_index, int end_index);

/*
    -transposes a matrix.
    -NEW matrix
*/
matrix *matrix_transpose(matrix *m);

/*
    -adds bias to matrix, even with multiple columns of x's
    -same output matrix as input matrix.
*/
matrix *add_bias(matrix *m, vec* bias);

/*
    -copies matrix with its values
*/
matrix *copy_matrix(matrix *m) ;

void free_matrix(matrix *m);


void matrix_print(matrix *m);

/*
    -v has to be column, w has to be row vector
*/
matrix *matrix_from_vec_mul_vec(vec *v, vec *w);

void *matrix_sub_matrix_elementwise(matrix *m, matrix *n, float learning_rate);


#endif