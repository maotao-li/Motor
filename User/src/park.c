/*=====================================================================================
 File name:        PARK.C                    
                    
 Originator:	Digital Control Systems Group
			Texas Instruments

 Alphascription:  Park Transformation                   

=====================================================================================
 History:
-------------------------------------------------------------------------------------
 08-15-2015	Version  Wang Yafei              Check
-------------------------------------------------------------------------------------*/

#include "park.h"
#include <math.h>

void park_calc(Park_str *v)
{	
  
    float Cosine,Sine;


     Cosine = cosf(v->Angle);
	 Sine   = sinf(v->Angle);

     v->Ds = v->Alpha * Cosine + v->Beta  * Sine;
     v->Qs = v->Beta  * Cosine - v->Alpha * Sine;
}


