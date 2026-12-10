################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../Application/User/Startup/startup_stm32n657b0hxq.s 

OBJS += \
./Application/User/Startup/startup_stm32n657b0hxq.o 

S_DEPS += \
./Application/User/Startup/startup_stm32n657b0hxq.d 


# Each subdirectory must supply rules for building sources it contributes
Application/User/Startup/%.o: ../Application/User/Startup/%.s Application/User/Startup/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m55 -g3 -DDEBUG -c -I../../../Appli/Core/Inc -I../../../Appli/X-CUBE-AI/App -I../../../Appli/X-CUBE-AI -I../../../Secure_nsclib -I../../../Middlewares/Third_Party/FreeRTOS/Source/include/ -I../../../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM55_NTZ/non_secure/ -I../../../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2/ -I../../../Middlewares/Third_Party/CMSIS/RTOS2/Include/ -I../../../Middlewares/ST/AI/Inc -I../../../Drivers/STM32N6xx_HAL_Driver/Inc -I../../../Drivers/CMSIS/Device/ST/STM32N6xx/Include -I../../../Drivers/STM32N6xx_HAL_Driver/Inc/Legacy -I../../../Drivers/CMSIS/Include -I../../../Middlewares/ai-postprocessing-wrapper/ -I../../../Middlewares/lib_vision_models_pp/lib_vision_models_pp/Inc -I../Application/User/sensors/vd55g1 -I../Application/User/sensors -I../Application/User/STM32_ISP_Library/isp/Inc -I../Application/User/STM32_ISP_Library/evision/Inc -I../../DSP/Include -I../../../Drivers/Apollo_Drivers/Semper_Flash_BSP/Inc -I../../../Drivers/Apollo_Drivers/Micron_Flash_BSP/Inc -I../Application/User/Test/inc -I../Application/User/Third_Party/debug_print/inc -I../Application/User/Third_Party/unity/inc -I../Application/User/Camera_BSP/inc -I../../../Middlewares/ST/AI/Npu/Devices/STM32N6XX -I../../../Middlewares/ST/AI/Npu/ll_aton -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-Application-2f-User-2f-Startup

clean-Application-2f-User-2f-Startup:
	-$(RM) ./Application/User/Startup/startup_stm32n657b0hxq.d ./Application/User/Startup/startup_stm32n657b0hxq.o

.PHONY: clean-Application-2f-User-2f-Startup

