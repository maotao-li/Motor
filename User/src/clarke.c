/*=====================================================================================
 File name:        CLARKE.C                    
                    
 Originator:	Digital Control Systems Group
			Texas Instruments

 Description:  Clarke Transformation                   

=====================================================================================
 History:
-------------------------------------------------------------------------------------
 08-15-2015	Version   Wang Yafei     Check
-------------------------------------------------------------------------------------*/

#include "clarke.h"
#include "param.h"
void clarke_calc(Clarke_str *v)
{	

 //  sqrt(3/2)= 1.2247448   1/sqrt(2) = 0.7071067 
   
   v->Alpha =  v->As;
   v->Beta = (v->As + 2 * v->Bs) * ONE_DIV_SQRT3;

}
