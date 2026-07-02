/*=====================================================================================
 File name:        IPARK.C                    
                    
 Originator:	Digital Control Systems Group
			Texas Instruments

 Dsscription:  Inverse Park Transformation                   

=====================================================================================
 History:
-------------------------------------------------------------------------------------
 08-15-2015	Version  Wang Yafei                  Check
-------------------------------------------------------------------------------------*/

#include "ipark.h"
#include <math.h>

void ipark_calc(Ipark_str *Str)
{	
   
    Str->Alpha = Str->Ds*cosf(Str->Angle) - Str->Qs*sinf(Str->Angle);      //得到旋转坐标系下alpha轴电压
    Str->Beta  = Str->Ds*sinf(Str->Angle) + Str->Qs*cosf(Str->Angle);      //得到旋转坐标系下beta轴电压

}


