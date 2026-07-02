#ifndef __RAMP_CNTL_H__
#define __RAMP_CNTL_H__

typedef struct {
				  float Slope;      //斜坡函数斜率
	              float Offset;
	              float UpLimit;    //上限值
	              float LowLimit;   //下限值
	              float Ts;         //采样值 即每单位执行一次时间
	              float Output;     //输出结果
	              void (*cal)();
}RampCntl_str; //斜坡函数结构体

#define RAMPCNTL_DEFAULTS { \
                              0,\
	                          0,\
	                          0,\
	                          0,\
	                          0,\
	                          0,\
                            (void	(*)()) ramp_calc,\
}
void ramp_calc(RampCntl_str *);

#endif

