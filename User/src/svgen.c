/*
 * svgen.c
 *
 *  Created on: 2018年4月25日
 *      Author: Administrator
 */
#include "svgen.h"



void svgen(Svgen_str * Str)
{
	float Uref1,Uref2,Uref3,X,Y,Z,t1,t2,Tmr1,Tmr2,Tmr3;
	int sector=0;

    Uref1=Str->Ubeta;                                                      // Va = Uq
    Uref2=(1.7320508f) *Str->Ualpha - Str->Ubeta;                       // Vb = 1/2*(sqrt(3)*Ud - Uq)         sqrt(3)/2=0.866
    Uref3=(-1.7320508f)*Str->Ualpha - Str->Ubeta;                       // Vc = -1/2*(sqrt(3)Ud + Uq)
    if(Uref1>0)                                               // 判断属于哪个扇区
        sector=1;                                                      // Va>0 则 a=1；否则a=0
    if(Uref2>0)                                               //
        sector=sector+2;                                               // Vb>0 则 b=1；否则b=0
    if(Uref3>0)                                               //
    	sector=sector+4;                                               // Vc>0 则 c=1; 否则c=0

    X=1.7320508f * Str->Ubeta / Str->Udc ;
    Y=(1.5f * Str->Ualpha + (0.8660254f)*Str->Ubeta) / Str->Udc;
    Z=(-1.5f *Str->Ualpha + (0.8660254f)*Str->Ubeta) / Str->Udc;

    switch(sector)
    {
    	case 1:                               //sector==1 对应扇区II
    		t1=Z;
    		t2=Y;
    		break;
    	case 2:                               //sector==2 对应扇区VI
    		t1=Y;
    		t2=-X;
    		break;
    	case 3:                               //sector==3 对应扇区I
    		t1=-Z;
    		t2=X;
    		break;
    	case 4:                               //sector==4 对应扇区IV
    		t1=-X;
    		t2=Z;
    		break;
    	case 5:                               //sector==5 对应扇区III
    		t1=X;
    		t2=-Y;
    		break;
    	case 6:                              //sector==6 对应扇区V
    		t1=-Y;
    		t2=-Z;
    		break;
    	default:                             //sector=0和sector=7时错误
    		t1=0;
    		t2=0;
    }

    if(t1+t2>=1)
    {
        t1 = t1/(t1+t2);
    	t2 = 1 - t1;
    }

    Tmr1=( (0.25f)*(1-t1-t2) );
    Tmr2=( Tmr1+(0.5f)*t1 ) ;
    Tmr3=( Tmr2+(0.5f)*t2 ) ;

    switch(sector)
    {
    	case 1:                               //sector==1 对应扇区II
    		Str->Ta=Tmr2;
    		Str->Tb=Tmr1;
    		Str->Tc=Tmr3;
    		break;
    	case 2:                               //sector==2 对应扇区VI
    		Str->Ta=Tmr1;
    		Str->Tb=Tmr3;
    		Str->Tc=Tmr2;
    		break;
    	case 3:                               //sector==3 对应扇区I
    		Str->Ta=Tmr1;
    		Str->Tb=Tmr2;
    		Str->Tc=Tmr3;
	 	    break;
    	case 4:                               //sector==4 对应扇区IV
    		Str->Ta=Tmr3;
    		Str->Tb=Tmr2;
    		Str->Tc=Tmr1;
    		break;
    	case 5:                               //sector==5 对应扇区III
    		Str->Ta=Tmr3;
    		Str->Tb=Tmr1;
    		Str->Tc=Tmr2;
    		break;
    	case 6:                              //sector==6 对应扇区V
    		Str->Ta=Tmr2;
    		Str->Tb=Tmr3;
    		Str->Tc=Tmr1;
    		break;
    	default:                             //sector=0和sector=7时错误
    		Str->Ta=Tmr1;
    		Str->Tb=Tmr1;
    		Str->Tc=Tmr1;
    		break;
    }
}


