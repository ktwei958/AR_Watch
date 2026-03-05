################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_config.c \
../Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_control.c \
../Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_dump.c \
../Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_interface.c 

C_DEPS += \
./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_config.d \
./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_control.d \
./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_dump.d \
./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_interface.d 

OBJS += \
./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_config.o \
./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_control.o \
./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_dump.o \
./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_interface.o 


# Each subdirectory must supply rules for building sources it contributes
Drivers/BSP/GH3220/Kernel_code/driver/src/%.o Drivers/BSP/GH3220/Kernel_code/driver/src/%.su Drivers/BSP/GH3220/Kernel_code/driver/src/%.cyclo: ../Drivers/BSP/GH3220/Kernel_code/driver/src/%.c Drivers/BSP/GH3220/Kernel_code/driver/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F412Cx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Drivers/BSP/inc -I../Middlewares/LVGL/GUI -I../Middlewares/LVGL/GUI/lvgl -I../Middlewares/LVGL/GUI/src -I../Middlewares/LVGL/GUI/lvgl/examples/porting -I../FATFS/Target -I../FATFS/App -I../Middlewares/Third_Party/FatFs/src -I../Drivers/BSP/GH3220/Kernel_code/driver/inc -I../Drivers/BSP/GH3220/Kernel_code/kernel/inc -I../Drivers/BSP/GH3220/Kernel_code/module/gh_agc -I"D:/Hiking/STM32F412/STM32F412_TEST_LVGL_SD260303/Drivers/BSP/GH3220/Kernel_code/module/gh_common" -I../Drivers/BSP/GH3220/Kernel_code/module/gh_ecg -I../Drivers/BSP/GH3220/Kernel_code/module/gh_other -I../Drivers/BSP/GH3220/Kernel_code/module/gh_protocol -I../Drivers/BSP/GH3220/Kernel_code/module/gh_soft_adt -I../Drivers/BSP/GH3220/Algo_code/goodix_algo_application/inc -I../Drivers/BSP/GH3220/Algo_code/goodix_algo_call/inc -I../Drivers/BSP/GH3220/Algo_code/goodix_algo_call/inc/hr_exc -I../Drivers/BSP/GH3220/Algo_code/goodix_algo_call/inc/spo2_pre_exc -I../Core/USER/APP/inc -I../Core/USER/APP/Pages/inc -I../Core/USER/Utils/lv_ext/inc -I../Core/USER/APP/Pages/Startup/inc -I../Core/USER/APP/Pages/Template/inc -I../Core/USER/APP/Pages/HeartRate/inc -I../Core/USER/Utils/Track_Parse/inc -I../Core/USER/Utils/Timer/inc -I../Core/USER/APP/Pages/InRace/inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-BSP-2f-GH3220-2f-Kernel_code-2f-driver-2f-src

clean-Drivers-2f-BSP-2f-GH3220-2f-Kernel_code-2f-driver-2f-src:
	-$(RM) ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_config.cyclo ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_config.d ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_config.o ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_config.su ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_control.cyclo ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_control.d ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_control.o ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_control.su ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_dump.cyclo ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_dump.d ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_dump.o ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_dump.su ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_interface.cyclo ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_interface.d ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_interface.o ./Drivers/BSP/GH3220/Kernel_code/driver/src/gh_drv_interface.su

.PHONY: clean-Drivers-2f-BSP-2f-GH3220-2f-Kernel_code-2f-driver-2f-src

