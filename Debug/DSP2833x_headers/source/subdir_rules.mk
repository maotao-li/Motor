################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Each subdirectory must supply rules for building sources it contributes
DSP2833x_headers/source/DSP2833x_GlobalVariableDefs.obj: ../DSP2833x_headers/source/DSP2833x_GlobalVariableDefs.c $(GEN_OPTS) $(GEN_HDRS)
	@echo 'Building file: $<'
	@echo 'Invoking: C2000 Compiler'
	"D:/CCS6/ccsv6/tools/compiler/ti-cgt-c2000_18.12.2.LTS/bin/cl2000" -v28 -ml -mt --float_support=fpu32 --include_path="D:/CCS6/ccsv6/tools/compiler/ti-cgt-c2000_18.12.2.LTS/include" --include_path="E:/CCS WorkSpace/Platform_PMSM_V1_7/lib/inc" --include_path="E:/CCS WorkSpace/Platform_PMSM_V1_7/DSP2833x_common/include" --include_path="E:/CCS WorkSpace/Platform_PMSM_V1_7/DSP2833x_headers/include" --include_path="E:/CCS WorkSpace/Platform_PMSM_V1_7/User/inc" --include_path="E:/CCS WorkSpace/Platform_PMSM_V1_7/Driver/inc" -g --diag_warning=225 --diag_wrap=off --display_error_number --preproc_with_compile --preproc_dependency="DSP2833x_headers/source/DSP2833x_GlobalVariableDefs.pp" --obj_directory="DSP2833x_headers/source" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: $<'
	@echo ' '


