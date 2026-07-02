/*
 * td.h
 *
 *  Created on: 2020年12月22日
 *      Author: SongtaoLi
 */

#ifndef USER_INC_TD_H_
#define USER_INC_TD_H_

/*================离散TD================*/
typedef struct{
               float v1,v2;//跟踪值 微分值
               float u;//输入
               float r;//增益
               float r0;
               float h;//步长
               float h0;
               float fhan;
               void(*cal)();
}td_discrete_str;

void td_discrete_cal(td_discrete_str * v);
#define TD_DISCRETE_DEFAULTS {\
                      0,0,\
                      0,\
                      0,0,\
                      0,0,\
                      0,\
                      (void (*)())td_discrete_cal,\
                    }

/*================连续TD================*/
typedef struct{
               float v1,v2;
               float u;
               float r;
               float r0;
               float h;
               void(*cal)();
}td_continuous_str;

void td_continuous_cal(td_continuous_str * v);
#define TD_CONTINUOUS_DEFAULTS {\
                      0,0,0,\
                      0,0,\
					  0,\
                      (void (*)())td_continuous_cal,\
                    }


#endif /* USER_INC_TD_H_ */
