################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../Core/USER/APP/Pages/src/AppFactory.cpp \
../Core/USER/APP/Pages/src/PM_Anim.cpp \
../Core/USER/APP/Pages/src/PM_Base.cpp \
../Core/USER/APP/Pages/src/PM_Drag.cpp \
../Core/USER/APP/Pages/src/PM_Router.cpp \
../Core/USER/APP/Pages/src/PM_State.cpp \
../Core/USER/APP/Pages/src/PageBase.cpp \
../Core/USER/APP/Pages/src/ResourceManager.cpp \
../Core/USER/APP/Pages/src/ResourcePool.cpp 

OBJS += \
./Core/USER/APP/Pages/src/AppFactory.o \
./Core/USER/APP/Pages/src/PM_Anim.o \
./Core/USER/APP/Pages/src/PM_Base.o \
./Core/USER/APP/Pages/src/PM_Drag.o \
./Core/USER/APP/Pages/src/PM_Router.o \
./Core/USER/APP/Pages/src/PM_State.o \
./Core/USER/APP/Pages/src/PageBase.o \
./Core/USER/APP/Pages/src/ResourceManager.o \
./Core/USER/APP/Pages/src/ResourcePool.o 

CPP_DEPS += \
./Core/USER/APP/Pages/src/AppFactory.d \
./Core/USER/APP/Pages/src/PM_Anim.d \
./Core/USER/APP/Pages/src/PM_Base.d \
./Core/USER/APP/Pages/src/PM_Drag.d \
./Core/USER/APP/Pages/src/PM_Router.d \
./Core/USER/APP/Pages/src/PM_State.d \
./Core/USER/APP/Pages/src/PageBase.d \
./Core/USER/APP/Pages/src/ResourceManager.d \
./Core/USER/APP/Pages/src/ResourcePool.d 


# Each subdirectory must supply rules for building sources it contributes
Core/USER/APP/Pages/src/%.o Core/USER/APP/Pages/src/%.su Core/USER/APP/Pages/src/%.cyclo: ../Core/USER/APP/Pages/src/%.cpp Core/USER/APP/Pages/src/subdir.mk
	arm-none-eabi-g++ "$<" -mcpu=cortex-m4 -std=gnu++14 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F412Cx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Drivers/BSP/inc -I../Middlewares/LVGL/GUI -I../Middlewares/LVGL/GUI/lvgl -I../Middlewares/LVGL/GUI/src -I../Middlewares/LVGL/GUI/lvgl/examples/porting -I../FATFS/Target -I../FATFS/App -I../Middlewares/Third_Party/FatFs/src -I../Drivers/BSP/GH3220/Kernel_code/driver/inc -I../Drivers/BSP/GH3220/Kernel_code/kernel/inc -I../Drivers/BSP/GH3220/Kernel_code/module/gh_agc -I"D:/Hiking/STM32F412/STM32F412_TEST_LVGL_SD260303/Drivers/BSP/GH3220/Kernel_code/module/gh_common" -I../Drivers/BSP/GH3220/Kernel_code/module/gh_ecg -I../Drivers/BSP/GH3220/Kernel_code/module/gh_other -I../Drivers/BSP/GH3220/Kernel_code/module/gh_protocol -I../Drivers/BSP/GH3220/Kernel_code/module/gh_soft_adt -I../Drivers/BSP/GH3220/Algo_code/goodix_algo_application/inc -I../Drivers/BSP/GH3220/Algo_code/goodix_algo_call/inc -I../Drivers/BSP/GH3220/Algo_code/goodix_algo_call/inc/hr_exc -I../Drivers/BSP/GH3220/Algo_code/goodix_algo_call/inc/spo2_pre_exc -I../Core/USER/APP/inc -I../Core/USER/APP/Pages/inc -I../Core/USER/Utils/lv_ext/inc -I../Core/USER/APP/Pages/Startup/inc -I../Core/USER/APP/Pages/Template/inc -I../Core/USER/APP/Pages/HeartRate/inc -I../Core/USER/Utils/Track_Parse/inc -I../Core/USER/Utils/Timer/inc -I../Core/USER/APP/Pages/InRace/inc -O0 -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -fno-use-cxa-atexit -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-USER-2f-APP-2f-Pages-2f-src

clean-Core-2f-USER-2f-APP-2f-Pages-2f-src:
	-$(RM) ./Core/USER/APP/Pages/src/AppFactory.cyclo ./Core/USER/APP/Pages/src/AppFactory.d ./Core/USER/APP/Pages/src/AppFactory.o ./Core/USER/APP/Pages/src/AppFactory.su ./Core/USER/APP/Pages/src/PM_Anim.cyclo ./Core/USER/APP/Pages/src/PM_Anim.d ./Core/USER/APP/Pages/src/PM_Anim.o ./Core/USER/APP/Pages/src/PM_Anim.su ./Core/USER/APP/Pages/src/PM_Base.cyclo ./Core/USER/APP/Pages/src/PM_Base.d ./Core/USER/APP/Pages/src/PM_Base.o ./Core/USER/APP/Pages/src/PM_Base.su ./Core/USER/APP/Pages/src/PM_Drag.cyclo ./Core/USER/APP/Pages/src/PM_Drag.d ./Core/USER/APP/Pages/src/PM_Drag.o ./Core/USER/APP/Pages/src/PM_Drag.su ./Core/USER/APP/Pages/src/PM_Router.cyclo ./Core/USER/APP/Pages/src/PM_Router.d ./Core/USER/APP/Pages/src/PM_Router.o ./Core/USER/APP/Pages/src/PM_Router.su ./Core/USER/APP/Pages/src/PM_State.cyclo ./Core/USER/APP/Pages/src/PM_State.d ./Core/USER/APP/Pages/src/PM_State.o ./Core/USER/APP/Pages/src/PM_State.su ./Core/USER/APP/Pages/src/PageBase.cyclo ./Core/USER/APP/Pages/src/PageBase.d ./Core/USER/APP/Pages/src/PageBase.o ./Core/USER/APP/Pages/src/PageBase.su ./Core/USER/APP/Pages/src/ResourceManager.cyclo ./Core/USER/APP/Pages/src/ResourceManager.d ./Core/USER/APP/Pages/src/ResourceManager.o ./Core/USER/APP/Pages/src/ResourceManager.su ./Core/USER/APP/Pages/src/ResourcePool.cyclo ./Core/USER/APP/Pages/src/ResourcePool.d ./Core/USER/APP/Pages/src/ResourcePool.o ./Core/USER/APP/Pages/src/ResourcePool.su

.PHONY: clean-Core-2f-USER-2f-APP-2f-Pages-2f-src

