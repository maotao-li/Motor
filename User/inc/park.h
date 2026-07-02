/* =================================================================================
File name:       PARK.H                     
                    
Originator:	Digital Control Systems Group
			Texas Instruments

Description: 
Header file containing constants, data type definitions, and 
function prototypes for the PARK.

=====================================================================================
 History:
-------------------------------------------------------------------------------------
 08-15-2015	Version Wang Yafei                     Check                           
------------------------------------------------------------------------------*/
#ifndef __PARK_H__
#define __PARK_H__

typedef struct {  float  Alpha;  		// Input: stationary d-axis stator variable 
									float  Beta;	 	// Input: stationary q-axis stator variable 
									float  Angle;		// Input: rotating angle (pu) 
									float  Ds;			// Output: rotating d-axis stator variable 
									float  Qs;			// Output: rotating q-axis stator variable 
									void  (*cal)();	// Pointer to calculation function
						   }  Park_str;	            

typedef Park_str *Park_str_handle;
/*-----------------------------------------------------------------------------
Default initalizer for the PARK object.
-----------------------------------------------------------------------------*/                     
#define PARK_DEFAULTS {   0, \
                          0, \
                          0, \
                          0, \
                          0, \
              			      (void (*)()) park_calc }

/*------------------------------------------------------------------------------
Prototypes for the functions in PARK.C
------------------------------------------------------------------------------*/
void park_calc(Park_str_handle);

#endif // __PARK_H__
