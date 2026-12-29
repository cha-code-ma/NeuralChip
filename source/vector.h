#ifndef VECTOR_H
#define VECTOR_H
#include "structs_enums.h"

float vec_mul(vec *v, vec *w);

vec * vector_init(int length, bool row_vector);

vec *vec_init(int count, ...);

bool vec_not_zero(vec v);

/*
 //doe bij main: srand(unsigned)time(NULL))  for seed
 */
vec *vec_rand(int length, bool row_vector);

vec *vec_add(vec *v, vec *w);

/*
    -return new vector
*/
vec *vec_sub(vec *v, vec *w);

bool vec_resize(vec *v, int length);

/*
    returns new vector
*/
vec *vec_element_wise_mul(vec *v, vec *w);

vec *vec_copy(vec *v);

void vec_free(vec *v);

void vector_print(vec * v);





float vec_min(vec *v);

float vec_max(vec *v);
/*
    -same vector
*/
void vec_transpose(vec *v);

vec *vec_slice(vec *v, int start_index, int end_index);

void vec_length(vec *v);
float vec_sum(vec *v);

void vector_print_no_newline(vec * v);

int max_string_length(const char* const kolomnamen, int length);
#endif