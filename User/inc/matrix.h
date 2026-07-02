/*
 * matrix.h
 *
 *  Created on: 2021年2月1日
 *      Author: SongtaoLi
 */

#ifndef USER_INC_MATRIX_H_
#define USER_INC_MATRIX_H_

typedef struct{
	float * p_matrix;       //指向矩阵存储位置的指针
	unsigned int matrix_dim[2];//矩阵维数
}Matrix_str;


void matrix_product(Matrix_str * a_v, Matrix_str * b_v, Matrix_str * res_v);
void matrix_product_val(Matrix_str * a_v, float val, Matrix_str * res_v);
//void matrix_copy(Matrix_str * a_v,Matrix_str * res_v);
void matrix_add(Matrix_str * a_v, Matrix_str * b_v, Matrix_str * res_v);
void matrix_subtract(Matrix_str * a_v, Matrix_str * b_v, Matrix_str * res_v);
void matrix_transpose(Matrix_str * a_v, Matrix_str * res_v);
void matrix_2d_inv(Matrix_str * a_v, Matrix_str * res_v);
#endif /* USER_INC_MATRIX_H_ */
