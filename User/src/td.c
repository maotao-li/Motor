/*
 * td.c
 *
 *  Created on: 2020Äê12ÔÂ22ÈÕ
 *      Author: SongtaoLi
 */
#include "td.h"
#include <math.h>

//inline float sign(float input)
//{
//    if(input>0)
//        return 1;
//    else if(input<0)
//        return -1;
//    else
//        return 0;
//}
float d,y,sy,sa;
float a,a0,a1,a2,v1,y_abs;
void td_discrete_cal(td_discrete_str * v)
{

    float temp1,temp2;
    v1 = v->u;
    d = v->h0*v->h0*v->r;
    a0 = v->h0*v->v2;
    y = v1 +a0;
    if(y<0)
    	y_abs = -y;
    else
    	y_abs = y;
    a1=sqrtf(d*(d+8*y_abs));

    if(y>=0)
    	temp1 = 1;
    else
    	temp1 = -1;
    a2=a0+temp1*(a1-d)/2;

    if((y+d)>=0)
    	temp1 = 1;
    else
    	temp1 = -1;
    if((y-d)>=0)
    	temp2 = 1;
    else
    	temp2 = -1;
    sy=(temp1-temp2)/2;

    a = (a0+y-a2)*sy+a2;
    if((a+d)>=0)
    	temp1 = 1;
    else
    	temp1 = -1;
    if((a-d)>=0)
    	temp2 = 1;
    else
    	temp2 = -1;
    sa=(temp1-temp2)/2;

    if(a>=0)
    	temp1 = 1;
    else
    	temp1 = -1;
    v->fhan = -v->r*(a/d-temp1)*sa - v->r*temp1;

    v->v1 = v->v1+v->h*v->v2;
    v->v2 = v->v2+v->h*v->fhan;
}


/**
 *
 *
 * */
void td_continuous_cal(td_continuous_str * v)
{
    float v2_abs,temp;
    if(v->v2<0)
        v2_abs = -v->v2;
    else
        v2_abs = v->v2;

    temp = v->v1 - v->u + v2_abs*v->v2/(2*v->r);
    if(temp<0)
        v->v2 = v->v2 + v->h*v->r;
    else
        v->v2 = v->v2 - v->h*v->r;
    v->v1 = v->v1 + v->h*v->v2;
}
