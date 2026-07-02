/*
 * pre_filter.h
 *
 *  Created on: 2020Äê8ÔÂ12ÈÕ
 *      Author: SongtaoLi
 */

#ifndef USER_INC_PRE_FILTER_H_
#define USER_INC_PRE_FILTER_H_

typedef struct {
	             //state varibles
	             float Basic;
	             float FirstHar[2];
	             float ThirdHar[2];
	             float FourthHar[2];
	             float SixthHar[2];
	             //input
	             float input;
	             float we;
	             //output
	             float output;
	             //parameter
	             float wp;
	             float Ts;
	             void (*cal)();
                }PreFilter_str;


#define PRE_FILTER_DEFAULTS {\
							 0,\
							 {0,0},\
							 {0,0},\
							 {0,0},\
							 {0,0},\
                             0,0,\
							 0,\
							 0,0,\
							 (void (*)())pre_filter_cal,\
                            }

void pre_filter_cal(PreFilter_str *v);


//typedef struct{
//				//input
//			    float input;
//			    //parameter
//			    float T; //time const  T = TS/(TS+ 1/(BI_PI*Cut Frequency))
//			    //output
//				float output;
//				void (*cal)();
//              }LowPassFlitter_str;
//#define LOWPASS_FILTER_DEFAULTS {\
//              	  	  	  	  	 0,\
//								 0,\
//								 0,\
//								 (void (*))lowpass_flter_cal()\
//                                }
//
//void lowpass_filter_cal(LowPassFlitter_str *);
#endif /* USER_INC_PRE_FILTER_H_ */
