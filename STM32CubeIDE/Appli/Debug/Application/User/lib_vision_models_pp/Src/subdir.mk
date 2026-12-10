################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Application/User/lib_vision_models_pp/Src/iseg_pp_yolov8.c \
../Application/User/lib_vision_models_pp/Src/mpe_pp_yolov8.c \
../Application/User/lib_vision_models_pp/Src/od_pp_centernet.c \
../Application/User/lib_vision_models_pp/Src/od_pp_fd_blazeface.c \
../Application/User/lib_vision_models_pp/Src/od_pp_ssd.c \
../Application/User/lib_vision_models_pp/Src/od_pp_ssd_st.c \
../Application/User/lib_vision_models_pp/Src/od_pp_st_yolox.c \
../Application/User/lib_vision_models_pp/Src/od_pp_yolov2.c \
../Application/User/lib_vision_models_pp/Src/od_pp_yolov4.c \
../Application/User/lib_vision_models_pp/Src/od_pp_yolov5.c \
../Application/User/lib_vision_models_pp/Src/od_pp_yolov8.c \
../Application/User/lib_vision_models_pp/Src/pd_pp_model.c \
../Application/User/lib_vision_models_pp/Src/spe_movenet_pp.c \
../Application/User/lib_vision_models_pp/Src/sseg_pp_deeplabv3.c \
../Application/User/lib_vision_models_pp/Src/vision_models_pp.c \
../Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_if32.c \
../Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_is8.c \
../Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_iu8.c 

OBJS += \
./Application/User/lib_vision_models_pp/Src/iseg_pp_yolov8.o \
./Application/User/lib_vision_models_pp/Src/mpe_pp_yolov8.o \
./Application/User/lib_vision_models_pp/Src/od_pp_centernet.o \
./Application/User/lib_vision_models_pp/Src/od_pp_fd_blazeface.o \
./Application/User/lib_vision_models_pp/Src/od_pp_ssd.o \
./Application/User/lib_vision_models_pp/Src/od_pp_ssd_st.o \
./Application/User/lib_vision_models_pp/Src/od_pp_st_yolox.o \
./Application/User/lib_vision_models_pp/Src/od_pp_yolov2.o \
./Application/User/lib_vision_models_pp/Src/od_pp_yolov4.o \
./Application/User/lib_vision_models_pp/Src/od_pp_yolov5.o \
./Application/User/lib_vision_models_pp/Src/od_pp_yolov8.o \
./Application/User/lib_vision_models_pp/Src/pd_pp_model.o \
./Application/User/lib_vision_models_pp/Src/spe_movenet_pp.o \
./Application/User/lib_vision_models_pp/Src/sseg_pp_deeplabv3.o \
./Application/User/lib_vision_models_pp/Src/vision_models_pp.o \
./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_if32.o \
./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_is8.o \
./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_iu8.o 

C_DEPS += \
./Application/User/lib_vision_models_pp/Src/iseg_pp_yolov8.d \
./Application/User/lib_vision_models_pp/Src/mpe_pp_yolov8.d \
./Application/User/lib_vision_models_pp/Src/od_pp_centernet.d \
./Application/User/lib_vision_models_pp/Src/od_pp_fd_blazeface.d \
./Application/User/lib_vision_models_pp/Src/od_pp_ssd.d \
./Application/User/lib_vision_models_pp/Src/od_pp_ssd_st.d \
./Application/User/lib_vision_models_pp/Src/od_pp_st_yolox.d \
./Application/User/lib_vision_models_pp/Src/od_pp_yolov2.d \
./Application/User/lib_vision_models_pp/Src/od_pp_yolov4.d \
./Application/User/lib_vision_models_pp/Src/od_pp_yolov5.d \
./Application/User/lib_vision_models_pp/Src/od_pp_yolov8.d \
./Application/User/lib_vision_models_pp/Src/pd_pp_model.d \
./Application/User/lib_vision_models_pp/Src/spe_movenet_pp.d \
./Application/User/lib_vision_models_pp/Src/sseg_pp_deeplabv3.d \
./Application/User/lib_vision_models_pp/Src/vision_models_pp.d \
./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_if32.d \
./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_is8.d \
./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_iu8.d 


# Each subdirectory must supply rules for building sources it contributes
Application/User/lib_vision_models_pp/Src/%.o Application/User/lib_vision_models_pp/Src/%.su Application/User/lib_vision_models_pp/Src/%.cyclo: ../Application/User/lib_vision_models_pp/Src/%.c Application/User/lib_vision_models_pp/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m55 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32N657xx -DLL_ATON_DUMP_DEBUG_API -DLL_ATON_PLATFORM=LL_ATON_PLAT_STM32N6 -DLL_ATON_OSAL=LL_ATON_OSAL_BARE_METAL -DLL_ATON_RT_MODE=LL_ATON_RT_ASYNC -DLL_ATON_SW_FALLBACK -DLL_ATON_EB_DBG_INFO -DLL_ATON_DBG_BUFFER_INFO_EXCLUDED=1 -c -I../../../Appli/Core/Inc -I../../../Appli/X-CUBE-AI/App -I../../../Appli/X-CUBE-AI -I../../../Secure_nsclib -I../../../Middlewares/Third_Party/FreeRTOS/Source/include/ -I../../../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM55_NTZ/non_secure/ -I../../../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2/ -I../../../Middlewares/Third_Party/CMSIS/RTOS2/Include/ -I../../../Middlewares/ST/AI/Inc -I../../../Middlewares/ai-postprocessing-wrapper/ -I../../../Middlewares/lib_vision_models_pp/lib_vision_models_pp/Inc -I../../../Drivers/STM32N6xx_HAL_Driver/Inc -I../../../Drivers/CMSIS/Device/ST/STM32N6xx/Include -I../../../Drivers/STM32N6xx_HAL_Driver/Inc/Legacy -I../../../Drivers/CMSIS/Include -I../Application/User/sensors/vd55g1 -I../Application/User/sensors -I../Application/User/STM32_ISP_Library/isp/Inc -I../Application/User/STM32_ISP_Library/evision/Inc -I../../DSP/Include -I../../../Drivers/Apollo_Drivers/Semper_Flash_BSP/Inc -I../../../Drivers/Apollo_Drivers/Micron_Flash_BSP/Inc -I../Application/User/Test/inc -I../Application/User/Third_Party/debug_print/inc -I../Application/User/Third_Party/unity/inc -I../Application/User/Camera_BSP/inc -I../../../Middlewares/ST/AI/Npu/Devices/STM32N6XX -I../../../Middlewares/ST/AI/Npu/ll_aton -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -mcmse -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Application-2f-User-2f-lib_vision_models_pp-2f-Src

clean-Application-2f-User-2f-lib_vision_models_pp-2f-Src:
	-$(RM) ./Application/User/lib_vision_models_pp/Src/iseg_pp_yolov8.cyclo ./Application/User/lib_vision_models_pp/Src/iseg_pp_yolov8.d ./Application/User/lib_vision_models_pp/Src/iseg_pp_yolov8.o ./Application/User/lib_vision_models_pp/Src/iseg_pp_yolov8.su ./Application/User/lib_vision_models_pp/Src/mpe_pp_yolov8.cyclo ./Application/User/lib_vision_models_pp/Src/mpe_pp_yolov8.d ./Application/User/lib_vision_models_pp/Src/mpe_pp_yolov8.o ./Application/User/lib_vision_models_pp/Src/mpe_pp_yolov8.su ./Application/User/lib_vision_models_pp/Src/od_pp_centernet.cyclo ./Application/User/lib_vision_models_pp/Src/od_pp_centernet.d ./Application/User/lib_vision_models_pp/Src/od_pp_centernet.o ./Application/User/lib_vision_models_pp/Src/od_pp_centernet.su ./Application/User/lib_vision_models_pp/Src/od_pp_fd_blazeface.cyclo ./Application/User/lib_vision_models_pp/Src/od_pp_fd_blazeface.d ./Application/User/lib_vision_models_pp/Src/od_pp_fd_blazeface.o ./Application/User/lib_vision_models_pp/Src/od_pp_fd_blazeface.su ./Application/User/lib_vision_models_pp/Src/od_pp_ssd.cyclo ./Application/User/lib_vision_models_pp/Src/od_pp_ssd.d ./Application/User/lib_vision_models_pp/Src/od_pp_ssd.o ./Application/User/lib_vision_models_pp/Src/od_pp_ssd.su ./Application/User/lib_vision_models_pp/Src/od_pp_ssd_st.cyclo ./Application/User/lib_vision_models_pp/Src/od_pp_ssd_st.d ./Application/User/lib_vision_models_pp/Src/od_pp_ssd_st.o ./Application/User/lib_vision_models_pp/Src/od_pp_ssd_st.su ./Application/User/lib_vision_models_pp/Src/od_pp_st_yolox.cyclo ./Application/User/lib_vision_models_pp/Src/od_pp_st_yolox.d ./Application/User/lib_vision_models_pp/Src/od_pp_st_yolox.o ./Application/User/lib_vision_models_pp/Src/od_pp_st_yolox.su ./Application/User/lib_vision_models_pp/Src/od_pp_yolov2.cyclo ./Application/User/lib_vision_models_pp/Src/od_pp_yolov2.d ./Application/User/lib_vision_models_pp/Src/od_pp_yolov2.o ./Application/User/lib_vision_models_pp/Src/od_pp_yolov2.su ./Application/User/lib_vision_models_pp/Src/od_pp_yolov4.cyclo ./Application/User/lib_vision_models_pp/Src/od_pp_yolov4.d ./Application/User/lib_vision_models_pp/Src/od_pp_yolov4.o ./Application/User/lib_vision_models_pp/Src/od_pp_yolov4.su ./Application/User/lib_vision_models_pp/Src/od_pp_yolov5.cyclo ./Application/User/lib_vision_models_pp/Src/od_pp_yolov5.d ./Application/User/lib_vision_models_pp/Src/od_pp_yolov5.o ./Application/User/lib_vision_models_pp/Src/od_pp_yolov5.su ./Application/User/lib_vision_models_pp/Src/od_pp_yolov8.cyclo ./Application/User/lib_vision_models_pp/Src/od_pp_yolov8.d ./Application/User/lib_vision_models_pp/Src/od_pp_yolov8.o ./Application/User/lib_vision_models_pp/Src/od_pp_yolov8.su ./Application/User/lib_vision_models_pp/Src/pd_pp_model.cyclo ./Application/User/lib_vision_models_pp/Src/pd_pp_model.d ./Application/User/lib_vision_models_pp/Src/pd_pp_model.o ./Application/User/lib_vision_models_pp/Src/pd_pp_model.su ./Application/User/lib_vision_models_pp/Src/spe_movenet_pp.cyclo ./Application/User/lib_vision_models_pp/Src/spe_movenet_pp.d ./Application/User/lib_vision_models_pp/Src/spe_movenet_pp.o ./Application/User/lib_vision_models_pp/Src/spe_movenet_pp.su ./Application/User/lib_vision_models_pp/Src/sseg_pp_deeplabv3.cyclo ./Application/User/lib_vision_models_pp/Src/sseg_pp_deeplabv3.d ./Application/User/lib_vision_models_pp/Src/sseg_pp_deeplabv3.o ./Application/User/lib_vision_models_pp/Src/sseg_pp_deeplabv3.su ./Application/User/lib_vision_models_pp/Src/vision_models_pp.cyclo ./Application/User/lib_vision_models_pp/Src/vision_models_pp.d ./Application/User/lib_vision_models_pp/Src/vision_models_pp.o ./Application/User/lib_vision_models_pp/Src/vision_models_pp.su ./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_if32.cyclo ./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_if32.d ./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_if32.o ./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_if32.su ./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_is8.cyclo ./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_is8.d ./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_is8.o ./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_is8.su ./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_iu8.cyclo ./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_iu8.d ./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_iu8.o ./Application/User/lib_vision_models_pp/Src/vision_models_pp_maxi_iu8.su

.PHONY: clean-Application-2f-User-2f-lib_vision_models_pp-2f-Src

