################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
Device/Src/%.o: ../Device/Src/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"D:/CCS/ccs/tools/compiler/ti-cgt-armllvm_4.0.4.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O2 -I"D:/ti-PROJECT_CCS/example" -I"D:/ti-PROJECT_CCS/example/Debug" -I"C:/ti/mspm0_sdk_2_10_00_04/source/third_party/CMSIS/Core/Include" -I"C:/ti/mspm0_sdk_2_10_00_04/source" -I"D:/ti-PROJECT_CCS/example/Device/Inc" -I"D:/ti-PROJECT_CCS/example/Utils/Inc" -I"D:/ti-PROJECT_CCS/example/BSP/Inc" -I"D:/ti-PROJECT_CCS/example/APP/Inc" -gdwarf-3 -Wall -MMD -MP -MF"Device/Src/$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


