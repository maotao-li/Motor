/*
 * svgen.h
 *
 *  Created on: 2018Äê4ÔÂ25ÈÕ
 *      Author: Administrator
 */

#ifndef USER_INC_SVGEN_H_
#define USER_INC_SVGEN_H_

typedef struct
{
	float  Ualpha; 			// Input: reference alpha-axis phase voltage
	float  Ubeta;			    // Input: reference beta-axis phase voltage
	float  Ta;				// Output: reference phase-a switching function
	float  Tb;				// Output: reference phase-b switching function
	float  Tc;				// Output: reference phase-c switching function
	float  Udc;
	void (*calc)();	    // Pointer to calculation function
} Svgen_str;

void svgen(Svgen_str * Str);

#define SVGEN_DEFAULTS {\
                        0,0,\
						0,0,0,\
						0,\
						(void (*)()) svgen\
                       }

#endif /* USER_INC_SVGEN_H_ */
