
#ifndef USER_INC_FluxActive_
#define USER_INC_FluxActive_
       
typedef struct{
	float vgama;
	float vsigma;
    
	float igama;
	float isigma;
    
	float speed;
    float position;
    
	float GamaFlux;
    float GamaState;
     
	float SigmaFlux;
    float SigmaState;
    
	float Gain1;
	float Gain2;
    
    float Rs;
    float Ld;
    float Lq;
    float pm_flux;
    
    float SampleTime;
    float ErrorGama;
    float ErrorSigma;

    void (*cal)();	
}Flux;

void Activeupdate(Flux * v);
#define Default_Active {\
0, 0, 0, 0, 0, 0, \
0.715, 0, 0, 0, 0, 0, 0, 0, 0, 0.715, 0, 0, 0,\
        (void (*)())Activeupdate,\
}               

#endif     
