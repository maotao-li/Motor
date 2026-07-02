/* =================================================================================
File name:       CLARKE.H                    
                    
Originator:	Digital Control Systems Group
			Texas Instruments

Description: 
Header file containing constants, data type definitions, and 
function prototypes for the CLARKE.
=====================================================================================
 History:
-------------------------------------------------------------------------------------
 06-15-2018	Version   Li Songtao          Modiyfy                                        
------------------------------------------------------------------------------*/
#ifndef __CLARKE_H__
#define __CLARKE_H__

typedef struct {  float  As;  		// Input: phase-a stator variable
				  float  Bs;		// Input: phase-b stator variable 
				  float  Alpha;		// Output: stationary d-axis stator variable 
				  float  Beta;		// Output: stationary q-axis stator variable
		 	 	  void  (*cal)();	// Pointer to calculation function
				 } Clarke_str;	            

typedef Clarke_str *Clarke_str_handle;
/*-----------------------------------------------------------------------------
Default initalizer for the CLARKE object.
-----------------------------------------------------------------------------*/                     
#define CLARKE_DEFAULTS { 0, \
                          0, \
                          0, \
                          0, \
              			  (void (*)())clarke_calc }

/*------------------------------------------------------------------------------
Prototypes for the functions in CLARKE.C
------------------------------------------------------------------------------*/
void clarke_calc(Clarke_str_handle);

#endif // __CLARKE_H__
