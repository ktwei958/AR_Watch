################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/USER/APP/Resource/Image/img_src_aid_supplies.c \
../Core/USER/APP/Resource/Image/img_src_ascend.c \
../Core/USER/APP/Resource/Image/img_src_battery.c \
../Core/USER/APP/Resource/Image/img_src_descend.c \
../Core/USER/APP/Resource/Image/img_src_eq_pace.c \
../Core/USER/APP/Resource/Image/img_src_heart.c 

C_DEPS += \
./Core/USER/APP/Resource/Image/img_src_aid_supplies.d \
./Core/USER/APP/Resource/Image/img_src_ascend.d \
./Core/USER/APP/Resource/Image/img_src_battery.d \
./Core/USER/APP/Resource/Image/img_src_descend.d \
./Core/USER/APP/Resource/Image/img_src_eq_pace.d \
./Core/USER/APP/Resource/Image/img_src_heart.d 

OBJS += \
./Core/USER/APP/Resource/Image/img_src_aid_supplies.o \
./Core/USER/APP/Resource/Image/img_src_ascend.o \
./Core/USER/APP/Resource/Image/img_src_battery.o \
./Core/USER/APP/Resource/Image/img_src_descend.o \
./Core/USER/APP/Resource/Image/img_src_eq_pace.o \
./Core/USER/APP/Resource/Image/img_src_heart.o 


# Each subdirectory must supply rules for building sources it contributes
Core/USER/APP/Resource/Image/%.o Core/USER/APP/Resource/Image/%.su Core/USER/APP/Resource/Image/%.cyclo: ../Core/USER/APP/Resource/Image/%.c Core/USER/APP/Resource/Image/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F412Cx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Drivers/BSP/inc -I../Middlewares/LVGL/GUI -I../Middlewares/LVGL/GUI/lvgl -I../Middlewares/LVGL/GUI/src -I../Middlewares/LVGL/GUI/lvgl/examples/porting -I../FATFS/Target -I../FATFS/App -I../Middlewares/Third_Party/FatFs/src -I../Drivers/BSP/GH3220/Kernel_code/driver/inc -I../Drivers/BSP/GH3220/Kernel_code/kernel/inc -I../Drivers/BSP/GH3220/Kernel_code/module/gh_agc -I"D:/Hiking/STM32F412/STM32F412_TEST_LVGL_SD260303/Drivers/BSP/GH3220/Kernel_code/module/gh_common" -I../Drivers/BSP/GH3220/Kernel_code/module/gh_ecg -I../Drivers/BSP/GH3220/Kernel_code/module/gh_other -I../Drivers/BSP/GH3220/Kernel_code/module/gh_protocol -I../Drivers/BSP/GH3220/Kernel_code/module/gh_soft_adt -I../Drivers/BSP/GH3220/Algo_code/goodix_algo_application/inc -I../Drivers/BSP/GH3220/Algo_code/goodix_algo_call/inc -I../Drivers/BSP/GH3220/Algo_code/goodix_algo_call/inc/hr_exc -I../Drivers/BSP/GH3220/Algo_code/goodix_algo_call/inc/spo2_pre_exc -I../Core/USER/APP/inc -I../Core/USER/APP/Pages/inc -I../Core/USER/Utils/lv_ext/inc -I../Core/USER/APP/Pages/Startup/inc -I../Core/USER/APP/Pages/Template/inc -I../Core/USER/APP/Pages/HeartRate/inc -I../Core/USER/Utils/Track_Parse/inc -I../Core/USER/Utils/Timer/inc -I../Core/USER/APP/Pages/InRace/inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-USER-2f-APP-2f-Resource-2f-Image

clean-Core-2f-USER-2f-APP-2f-Resource-2f-Image:
	-$(RM) ./Core/USER/APP/Resource/Image/img_src_aid_supplies.cyclo ./Core/USER/APP/Resource/Image/img_src_aid_supplies.d ./Core/USER/APP/Resource/Image/img_src_aid_supplies.o ./Core/USER/APP/Resource/Image/img_src_aid_supplies.su ./Core/USER/APP/Resource/Image/img_src_ascend.cyclo ./Core/USER/APP/Resource/Image/img_src_ascend.d ./Core/USER/APP/Resource/Image/img_src_ascend.o ./Core/USER/APP/Resource/Image/img_src_ascend.su ./Core/USER/APP/Resource/Image/img_src_battery.cyclo ./Core/USER/APP/Resource/Image/img_src_battery.d ./Core/USER/APP/Resource/Image/img_src_battery.o ./Core/USER/APP/Resource/Image/img_src_battery.su ./Core/USER/APP/Resource/Image/img_src_descend.cyclo ./Core/USER/APP/Resource/Image/img_src_descend.d ./Core/USER/APP/Resource/Image/img_src_descend.o ./Core/USER/APP/Resource/Image/img_src_descend.su ./Core/USER/APP/Resource/Image/img_src_eq_pace.cyclo ./Core/USER/APP/Resource/Image/img_src_eq_pace.d ./Core/USER/APP/Resource/Image/img_src_eq_pace.o ./Core/USER/APP/Resource/Image/img_src_eq_pace.su ./Core/USER/APP/Resource/Image/img_src_heart.cyclo ./Core/USER/APP/Resource/Image/img_src_heart.d ./Core/USER/APP/Resource/Image/img_src_heart.o ./Core/USER/APP/Resource/Image/img_src_heart.su

.PHONY: clean-Core-2f-USER-2f-APP-2f-Resource-2f-Image

