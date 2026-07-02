/*
 * matrix.c
 *
 *  Created on: 2021年2月1日
 *      Author: SongtaoLi
 */

/** @说明: 增加计算速度，dsp中略去了各个矩阵运算的条件判断，其实这是很危险的
 **
 * */
#include "matrix.h"

/**
* @brief: 矩阵乘法
* @param: 矩阵a,b,计算结果矩阵
*/
void matrix_product(Matrix_str * a_v, Matrix_str * b_v, Matrix_str * res_v)
{
	unsigned int i, k, j;
	float Sum;
//	if (a_v->matrix_dim[1] != b_v->matrix_dim[0])
//		return 0;
	for (i = 0; i < a_v->matrix_dim[0]; i++)
	for (k = 0; k < b_v->matrix_dim[1]; k++)
	{
		Sum = 0;
		for (j = 0; j < a_v->matrix_dim[1]; j++)
		{
			Sum = Sum + (*(a_v->p_matrix+i*a_v->matrix_dim[1]+j)) * (*(b_v->p_matrix + j*b_v->matrix_dim[1] + k));
		}
		*(res_v->p_matrix+i*b_v->matrix_dim[1]+k) = Sum;
	}
}

/**
* @brief: 矩阵乘数值
* @param: 矩阵a,b,计算结果矩阵
*/
void matrix_product_val(Matrix_str * a_v, float val, Matrix_str * res_v)
{
	unsigned int i, k;
	for (i = 0; i < a_v->matrix_dim[0]; i++)
	for (k = 0; k < a_v->matrix_dim[0]; k++)
	{
		*(res_v->p_matrix+i*a_v->matrix_dim[0]+k) = val * (*(a_v->p_matrix+i*a_v->matrix_dim[0]+k));
	}
}

///**
//* @brief: 矩阵复制
//* @param: 矩阵a,b,计算结果矩阵
//*/
//void matrix_copy(Matrix_str * a_v,Matrix_str * res_v)
//{
//	unsigned int i, k;
//	for (i = 0; i < a_v->matrix_dim[0]; i++)
//	for (k = 0; k < a_v->matrix_dim[0]; k++)
//	{
//		*(res_v->p_matrix+i*a_v->matrix_dim[0]+k) = (*(a_v->p_matrix+i*a_v->matrix_dim[0]+k));
//	}
//}


/**
* @brief: 矩阵加法
* @param:
*/
void matrix_add(Matrix_str * a_v, Matrix_str * b_v, Matrix_str * res_v)
{
	unsigned int i, k;
//	if ( (a_v->matrix_dim[0] != b_v->matrix_dim[0]) || (a_v->matrix_dim[1] != b_v->matrix_dim[1]) )
//		return 0;
	for (i = 0; i < a_v->matrix_dim[0]; i++)
	for (k = 0; k < a_v->matrix_dim[1]; k++)
	{
		*(res_v->p_matrix + i*a_v->matrix_dim[1] + k) = *(a_v->p_matrix + i*a_v->matrix_dim[1] + k) + *(b_v->p_matrix + i*a_v->matrix_dim[1] + k);
	}
}
/**
* @brief: 矩阵减法
* @param:
*/
void matrix_subtract(Matrix_str * a_v, Matrix_str * b_v, Matrix_str * res_v)
{
	unsigned int i, k;
//	if ( (a_v->matrix_dim[0] != b_v->matrix_dim[0]) || (a_v->matrix_dim[1] != b_v->matrix_dim[1]) )
//		return 0;
	for (i = 0; i < a_v->matrix_dim[0]; i++)
	for (k = 0; k < a_v->matrix_dim[1]; k++)
	{
		*(res_v->p_matrix + i*a_v->matrix_dim[1] + k) = *(a_v->p_matrix + i*a_v->matrix_dim[1] + k) - *(b_v->p_matrix + i*a_v->matrix_dim[1] + k);
	}
}
/**
* @brief: 矩阵转置
*/
void matrix_transpose(Matrix_str * a_v, Matrix_str * res_v)
{
	int i, j;
	for (i = 0; i < a_v->matrix_dim[0]; i++)
	for (j = 0; j < a_v->matrix_dim[1]; j++)
		*(res_v->p_matrix + res_v->matrix_dim[0] *j + i) = *(a_v->p_matrix + a_v->matrix_dim[1]*i + j);
}
/**
* @brief: 二阶矩阵求逆
*/
void matrix_2d_inv(Matrix_str * a_v, Matrix_str * res_v)
{
	float det;
//	if(a_v->matrix_dim[0]!=2 || a_v->matrix_dim[1]!=2)
//		return 0;
	det = a_v->p_matrix[0]*a_v->p_matrix[3] - a_v->p_matrix[1]*a_v->p_matrix[2];
//	if(det==0)
//		return 0;
//	else
//	{
		res_v->p_matrix[0] = a_v->p_matrix[3]/det;
		res_v->p_matrix[3] = a_v->p_matrix[0]/det;
		res_v->p_matrix[1] = - a_v->p_matrix[1]/det;
		res_v->p_matrix[2] = - a_v->p_matrix[2]/det;
//	}
}
