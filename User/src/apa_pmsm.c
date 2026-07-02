/*
 * apa_pmsm.c
 *
 *  Created on: 2021年2月1日
 *      Author: SongtaoLi
 */
#include "apa_pmsm.h"

Matrix_str matr_deta;
Matrix_str matr_x;
Matrix_str matr_x_t;
Matrix_str matr_y;

Matrix_str matr_i;//单位矩阵
float apa_i[2][2]={1,0,0,1};

Matrix_str matr_res1;
float apa_res1[2];
Matrix_str matr_res2;
float apa_res2[2][2];
Matrix_str matr_res3;
float apa_res3[2][2];
Matrix_str matr_res4;
float apa_res4[2];

/**
* @brief:APA初始化函数
* @param:
*/
void apa_pmsm_init(apa_str * v)
{
	matr_deta.matrix_dim[0]=2;
    matr_deta.matrix_dim[1]=1;
	matr_deta.p_matrix = v->deta;

	matr_x.matrix_dim[0]=2;
	matr_x.matrix_dim[1]=2;
	matr_x.p_matrix = (float *)v->x;

    matr_x_t.matrix_dim[0]=2;
	matr_x_t.matrix_dim[1]=2;
	matr_x_t.p_matrix = (float *)v->x_t;

    matr_y.matrix_dim[0] = 2;
	matr_y.matrix_dim[1] = 1;
	matr_y.p_matrix = v->y;

    //单位矩阵赋值时完成了数乘
    matr_i.matrix_dim[0] =2;
	matr_i.matrix_dim[1] =2;
	matr_i.p_matrix =(float *)apa_i;
    *(matr_i.p_matrix) = v->lambda;
    *(matr_i.p_matrix+3) = v->lambda;

	matr_res1.matrix_dim[0] =2;
	matr_res1.matrix_dim[1] =1;
	matr_res1.p_matrix = apa_res1;

	matr_res2.matrix_dim[0] =2;
	matr_res2.matrix_dim[1] =2;
	matr_res2.p_matrix = (float *)apa_res2;

	matr_res3.matrix_dim[0] =2;
	matr_res3.matrix_dim[1] =2;
	matr_res3.p_matrix = (float *)apa_res3;

    matr_res4.matrix_dim[0] =2;
	matr_res4.matrix_dim[1] =1;
	matr_res4.p_matrix = apa_res4;
}

/**
* @brief:apa计算函数
* @param:
*/
void apa_pmsm_cal(apa_str * v)
{
    matrix_transpose(&matr_x_t,&matr_x);

 	matrix_product(&matr_x_t,&matr_deta,&matr_res1);//
    matrix_subtract(&matr_y,&matr_res1,&matr_res1);//

	matrix_product(&matr_x_t,&matr_x,&matr_res2);
    matrix_add(&matr_i,&matr_res2,&matr_res2);
    matrix_2d_inv(&matr_res2,&matr_res3);

    matrix_product(&matr_res3,&matr_res1,&matr_res4); //这里是左乘还是右乘？先按照左乘

    matrix_product_val(&matr_x,v->mu,&matr_res2);
    matrix_product(&matr_res2,&matr_res4,&matr_res1);
    matrix_add(&matr_deta,&matr_res1,&matr_deta); //计算值更新
}


