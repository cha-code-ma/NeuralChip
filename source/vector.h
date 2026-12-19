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
vec *vec_rand(int length);

vec *vec_add(vec *v, vec *w);


vec *vec_sub(vec *v, vec *w);

#endif