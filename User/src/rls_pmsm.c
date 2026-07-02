/*
 * rls_pmsm.c
 *
 *  Created on: 2020年11月24日
 *      Author: SongtaoLi
 */

#include "rls_pmsm.h"


Matrix_str matrix_P;
Matrix_str matrix_K;
Matrix_str matrix_PHI_T;
Matrix_str matrix_I;
Matrix_str matrix_THETA;
Matrix_str matrix_Y;
float I[2][2]={1,0,0,1};

Matrix_str matrix_res1;
float res1[2][2];
Matrix_str matrix_res2;
float res2[2][2];
Matrix_str matrix_res3;
float res3[2][2];
Matrix_str matrix_res4;
float res4[2][2];
Matrix_str matrix_res5;
float res5[2];
Matrix_str matrix_res6;
float res6[2];
/**
* @brief:最小二乘法初始化函数
* @param:
*/
void rls_pmsm_init(RLS_str * v)
{
	matrix_K.matrix_dim[0]=2;
    matrix_K.matrix_dim[1]=2;
	matrix_K.p_matrix = (float *)v->K;

	matrix_P.matrix_dim[0]=2;
	matrix_P.matrix_dim[1]=2;
	matrix_P.p_matrix = (float *)v->P;

    matrix_PHI_T.matrix_dim[0]=2;
	matrix_PHI_T.matrix_dim[1]=2;
	matrix_PHI_T.p_matrix = (float *)v->PHI_T;

	matrix_THETA.matrix_dim[0] = 2;
	matrix_THETA.matrix_dim[1] = 1;
	matrix_THETA.p_matrix = (float *)v->THETA;

	matrix_Y.matrix_dim[0] = 2;
	matrix_Y.matrix_dim[1] = 1;
	matrix_Y.p_matrix = v->Y;

	matrix_res1.matrix_dim[0] =2;
	matrix_res1.matrix_dim[1] =2;
	matrix_res1.p_matrix = (float *)res1;

    matrix_res2.matrix_dim[0] =2;
	matrix_res2.matrix_dim[1] =2;
	matrix_res2.p_matrix = (float *)res2;

	matrix_res3.matrix_dim[0] =2;
	matrix_res3.matrix_dim[1] =2;
	matrix_res3.p_matrix = (float *)res3;

    matrix_res4.matrix_dim[0] =2;
	matrix_res4.matrix_dim[1] =2;
	matrix_res4.p_matrix = (float *)res4;

	matrix_res5.matrix_dim[0] =2;
	matrix_res5.matrix_dim[1] =1;
	matrix_res5.p_matrix = res5;

	matrix_res6.matrix_dim[0] =2;
	matrix_res6.matrix_dim[1] =1;
	matrix_res6.p_matrix = res6;

	matrix_I.matrix_dim[0] =2;
	matrix_I.matrix_dim[1] =2;
	matrix_I.p_matrix =(float *)I;
}



/**
* @brief:最小二乘法计算函数
* @param:
*/
void rls_pmsm_cal(RLS_str * v)
{

	matrix_transpose(&matrix_PHI_T,&matrix_res1);
	matrix_product(&matrix_P,&matrix_res1,&matrix_res2);//res2不能动了

	matrix_product(&matrix_PHI_T,&matrix_P,&matrix_res3);
	matrix_product(&matrix_res3,&matrix_res1,&matrix_res4);
	matrix_product_val(&matrix_I,v->Lambda,&matrix_res1); //Lamda*单位阵
	matrix_add(&matrix_res1,&matrix_res4,&matrix_res3);
	matrix_2d_inv(&matrix_res3,&matrix_res1);
	matrix_product(&matrix_res2,&matrix_res1,&matrix_K); //K计算完毕
	matrix_product(&matrix_K,&matrix_PHI_T,&matrix_res1);
	matrix_subtract(&matrix_I,&matrix_res1,&matrix_res2);
	matrix_product(&matrix_res2,&matrix_P,&matrix_res1);
	matrix_product_val(&matrix_res1,1/v->Lambda,&matrix_P);//P计算完毕
	matrix_product(&matrix_PHI_T,&matrix_THETA,&matrix_res5);
	matrix_subtract(&matrix_Y,&matrix_res5,&matrix_res6);
	matrix_product(&matrix_K,&matrix_res6,&matrix_res5);
	matrix_add(&matrix_THETA,&matrix_res5,&matrix_THETA); //THETA更新完毕
}



