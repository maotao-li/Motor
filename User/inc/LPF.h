
#ifndef USER_INC_LPF_
#define USER_INC_LPF_
typedef struct {
    float wc;
    float Gama_In;
    float Sigma_In;
    float Gama_Out;
    float Sigma_Out;
    float SampleTime;
     void (*cal)();	
}LP_Filter;
#define Default_LPF {\
0, 0, 0, 0.6838, 0, 0, (void (*)())LPF_Filter,\
}

void LPF_Filter(LP_Filter* P){
    P->Gama_Out     =   P->Gama_Out  + P->wc*P->SampleTime*(P->Gama_In - P->Gama_Out);
    P->Sigma_Out    =   P->Sigma_Out + P->wc*P->SampleTime*(P->Sigma_In - P->Sigma_Out);
}
#endif    

