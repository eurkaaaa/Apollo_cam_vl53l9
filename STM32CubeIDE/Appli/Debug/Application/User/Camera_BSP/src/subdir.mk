################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Application/User/Camera_BSP/src/apollo.c \
../Application/User/Camera_BSP/src/cmw_camera.c \
../Application/User/Camera_BSP/src/cmw_utils.c \
../Application/User/Camera_BSP/src/crop_img.c 

OBJS += \
./Application/User/Camera_BSP/src/apollo.o \
./Application/User/Camera_BSP/src/cmw_camera.o \
./Application/User/Camera_BSP/src/cmw_utils.o \
./Application/User/Camera_BSP/src/crop_img.o 

C_DEPS += \
./Application/User/Camera_BSP/src/apollo.d \
./Application/User/Camera_BSP/src/cmw_camera.d \
./Application/User/Camera_BSP/src/cmw_utils.d \
./Application/User/Camera_BSP/src/crop_img.d 


# Each subdirectory must supply rules for building sources it contributes
Application/User/Camera_BSP/src/%.o Application/User/Camera_BSP/src/%.su Application/User/Camera_BSP/src/%.cyclo: ../Application/User/Camera_BSP/src/%.c Application/User/Camera_BSP/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m55 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32N657xx -DLL_ATON_DUMP_DEBUG_API -DLL_ATON_PLATFORM=LL_ATON_PLAT_STM32N6 -DLL_ATON_OSAL=LL_ATON_OSAL_BARE_METAL -DLL_ATON_RT_MODE=LL_ATON_RT_ASYNC -DLL_ATON_SW_FALLBACK -DLL_ATON_EB_DBG_INFO -DLL_ATON_DBG_BUFFER_INFO_EXCLUDED=1 -c -I../../../Appli/Core/Inc -I../../../Appli/X-CUBE-AI/App -I../../../Appli/X-CUBE-AI -I../../../Secure_nsclib -I../../../Middlewares/Third_Party/FreeRTOS/Source/include/ -I../../../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM55_NTZ/non_secure/ -I../../../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2/ -I../../../Middlewares/Third_Party/CMSIS/RTOS2/Include/ -I../../../Middlewares/ST/AI/Inc -I../../../Middlewares/ai-postprocessing-wrapper/ -I../../../Middlewares/lib_vision_models_pp/lib_vision_models_pp/Inc -I../../../Drivers/STM32N6xx_HAL_Driver/Inc -I../../../Drivers/CMSIS/Device/ST/STM32N6xx/Include -I../../../Drivers/STM32N6xx_HAL_Driver/Inc/Legacy -I../../../Drivers/CMSIS/Include -I../Application/User/sensors/vd55g1 -I../Application/User/sensors -I../Application/User/STM32_ISP_Library/isp/Inc -I../Application/User/STM32_ISP_Library/evision/Inc -I../../DSP/Include -I../../../Drivers/Apollo_Drivers/Semper_Flash_BSP/Inc -I../../../Drivers/Apollo_Drivers/Micron_Flash_BSP/Inc -I../Application/User/Test/inc -I../Application/User/Third_Party/debug_print/inc -I../Application/User/Third_Party/unity/inc -I../Application/User/Camera_BSP/inc -I../../../Middlewares/ST/AI/Npu/Devices/STM32N6XX -I../../../Middlewares/ST/AI/Npu/ll_aton -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -mcmse -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Application-2f-User-2f-Camera_BSP-2f-src

clean-Application-2f-User-2f-Camera_BSP-2f-src:
	-$(RM) ./Application/User/Camera_BSP/src/apollo.cyclo ./Application/User/Camera_BSP/src/apollo.d ./Application/User/Camera_BSP/src/apollo.o ./Application/User/Camera_BSP/src/apollo.su ./Application/User/Camera_BSP/src/cmw_camera.cyclo ./Application/User/Camera_BSP/src/cmw_camera.d ./Application/User/Camera_BSP/src/cmw_camera.o ./Application/User/Camera_BSP/src/cmw_camera.su ./Application/User/Camera_BSP/src/cmw_utils.cyclo ./Application/User/Camera_BSP/src/cmw_utils.d ./Application/User/Camera_BSP/src/cmw_utils.o ./Application/User/Camera_BSP/src/cmw_utils.su ./Application/User/Camera_BSP/src/crop_img.cyclo ./Application/User/Camera_BSP/src/crop_img.d ./Application/User/Camera_BSP/src/crop_img.o ./Application/User/Camera_BSP/src/crop_img.su

.PHONY: clean-Application-2f-User-2f-Camera_BSP-2f-src

