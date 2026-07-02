/*
 * pm_forward_volt.c
 *
 *  Created on: 2020Äê7ÔÂ13ÈÕ
 *      Author: SongtaoLi
 */
#include "pm_forward_volt.h"

void pm_forward_volt(PMForwardVolt_str *v)
{
    v->Esm = v->Rs*v->Id - v->Ws*v->Lq*v->Iq;
    v->Est = v->Rs*v->Iq + v->Ws*(v->Ld*v->Id+v->Phif);
}



