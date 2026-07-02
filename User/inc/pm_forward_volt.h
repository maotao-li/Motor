#ifndef __PM_FORWARD_VOLT_H__
#define __PM_FORWARD_VOLT_H__


typedef struct{
    float Id;   //id给定值
    float Iq;   //iq给定值
    float Ws;      //同步转速
    
    float Rs;
    float Ld;
    float Lq;
    float Phif;
    
    float Esm;    //d轴反电动势
    float Est;    //q轴反电动势
    void (*cal)();
}PMForwardVolt_str;


#define PM_FORWARD_VOLT_DEFAULTS {\
                               0,0,0,\
                               0,0,0,0,\
                               0,0,\
                               (void (*)())pm_forward_volt}

void pm_forward_volt(PMForwardVolt_str *v);


#endif
