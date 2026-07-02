#ifndef __EMF_H__
#define __EMF_H__

#ifndef __PI_STR__
#define __PI_STR__
typedef struct { 
                   float Kp;
	               float Ki;
	               float err;
	               float IntVal;
	               float Out;
}PI_str;
#endif

typedef struct {
                   float i_alpha;
	               float i_beta;
	               float u_alpha;
	               float u_beta;
	               float we;
                   volatile  PI_str Emf_PI_a;
	               volatile  PI_str Emf_PI_b;
	               float Ld;
	               float Lq;
	               float R;
	               float Ts;
	               float i_alpha_est;
	               float i_beta_est;
	               float Emf_alpha;
	               float Emf_beta;   
                 void (*cal)();	
}EMF_str;

#define EMF_DEFAULTS { \
                       0,0,0,0,\
	                   0,\
	                   {0,0,0,0,0},\
					   {0,0,0,0,0},\
						0,0,0,\
						0,\
						0,0,\
						0,0,\
						(void (*)())emf_cal\
}
void emf_cal(EMF_str *);
#endif

