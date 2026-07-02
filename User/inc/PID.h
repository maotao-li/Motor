#ifndef __PID_H__
#define __PID_H__


/*****PID模式 枚举体声明*****/
typedef enum {
	LLAST	= 0,
	LAST 	= 1,
	NOW 	= 2,
}PID_MODE;

typedef struct
{
    float Kp;
	float Ki;
	float Kd;
	float p_out;
	float i_out;
	float d_out;
	float Error[3];
	float OutMin;
	float OutMax;
	float IntegUpper;
	float IntegLower;
	float Ref;
	float Fdb;
	float Out;
	float Ts;
	void (*cal)();
}pid_str;

void pid_cal(pid_str * Str);
void pid_cal2(pid_str *Str);

#define PID_DEFAULTS   {\
	                    0,0,0,\
						0,0,0,\
						{0,0,0},\
						0,0,\
						0,0,\
						0,0,\
						0,\
						0,\
						(void (*)()) pid_cal2,\
					   }
	
#endif  //end of pid.h 
