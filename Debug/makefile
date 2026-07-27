################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

CG_TOOL_ROOT := D:/CCS/ccs/tools/compiler/ti-cgt-armllvm_4.0.4.LTS

GEN_OPTS__FLAG := @"./device.opt" 
GEN_CMDS__FLAG := -Wl,-l"./device_linker.cmd" 

ORDERED_OBJS += \
"./ti_msp_dl_config.o" \
"./startup_mspm0g350x_ticlang.o" \
"./main.o" \
"./APP/Src/Task_Blue.o" \
"./BSP/Src/Delay.o" \
"./BSP/Src/OLED.o" \
"./BSP/Src/Serial.o" \
"./BSP/Src/Trace_BSP.o" \
"./Device/Src/Blue.o" \
"./Device/Src/DO_Device.o" \
"./Device/Src/Key.o" \
"./Device/Src/Serial_Packet.o" \
"./Device/Src/Serial_Stream.o" \
"./Utils/Src/FIFO.o" \
"./Utils/Src/PID.o" \
"./Utils/Src/SoftTimer.o" \
"./Utils/Src/Trace.o" \
$(GEN_CMDS__FLAG) \
-Wl,-ldevice.cmd.genlibs \
-Wl,-llibc.a \

-include ../makefile.init

RM := DEL /F
RMDIR := RMDIR /S/Q

# All of the sources participating in the build are defined here
-include sources.mk
-include subdir_vars.mk
-include APP/Src/subdir_vars.mk
-include BSP/Src/subdir_vars.mk
-include Device/Src/subdir_vars.mk
-include Utils/Src/subdir_vars.mk
-include subdir_rules.mk
-include APP/Src/subdir_rules.mk
-include BSP/Src/subdir_rules.mk
-include Device/Src/subdir_rules.mk
-include Utils/Src/subdir_rules.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(C55_DEPS)),)
-include $(C55_DEPS)
endif
ifneq ($(strip $(C_UPPER_DEPS)),)
-include $(C_UPPER_DEPS)
endif
ifneq ($(strip $(S67_DEPS)),)
-include $(S67_DEPS)
endif
ifneq ($(strip $(S62_DEPS)),)
-include $(S62_DEPS)
endif
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(OPT_DEPS)),)
-include $(OPT_DEPS)
endif
ifneq ($(strip $(C??_DEPS)),)
-include $(C??_DEPS)
endif
ifneq ($(strip $(ASM_UPPER_DEPS)),)
-include $(ASM_UPPER_DEPS)
endif
ifneq ($(strip $(S??_DEPS)),)
-include $(S??_DEPS)
endif
ifneq ($(strip $(C64_DEPS)),)
-include $(C64_DEPS)
endif
ifneq ($(strip $(CXX_DEPS)),)
-include $(CXX_DEPS)
endif
ifneq ($(strip $(S64_DEPS)),)
-include $(S64_DEPS)
endif
ifneq ($(strip $(CLA_DEPS)),)
-include $(CLA_DEPS)
endif
ifneq ($(strip $(S55_DEPS)),)
-include $(S55_DEPS)
endif
ifneq ($(strip $(SV7A_DEPS)),)
-include $(SV7A_DEPS)
endif
ifneq ($(strip $(C62_DEPS)),)
-include $(C62_DEPS)
endif
ifneq ($(strip $(C67_DEPS)),)
-include $(C67_DEPS)
endif
ifneq ($(strip $(K_DEPS)),)
-include $(K_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
ifneq ($(strip $(CC_DEPS)),)
-include $(CC_DEPS)
endif
ifneq ($(strip $(C++_DEPS)),)
-include $(C++_DEPS)
endif
ifneq ($(strip $(C43_DEPS)),)
-include $(C43_DEPS)
endif
ifneq ($(strip $(S43_DEPS)),)
-include $(S43_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(CPP_DEPS)),)
-include $(CPP_DEPS)
endif
ifneq ($(strip $(SA_DEPS)),)
-include $(SA_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
EXE_OUTPUTS += \
example.out 

EXE_OUTPUTS__QUOTED += \
"example.out" 


# All Target
all: $(OBJS) $(GEN_CMDS)
	@$(MAKE) --no-print-directory -Onone "example.out"

# Tool invocations
example.out: $(OBJS) $(GEN_CMDS)
	@echo 'Arm Linker - building target: "$@"'
	"D:/CCS/ccs/tools/compiler/ti-cgt-armllvm_4.0.4.LTS/bin/tiarmclang.exe" @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O2 -gdwarf-3 -Wall -Wl,-m"example.map" -Wl,-i"C:/ti/mspm0_sdk_2_10_00_04/source" -Wl,-i"D:/ti-PROJECT_CCS/example" -Wl,-i"D:/ti-PROJECT_CCS/example/Debug/syscfg" -Wl,-i"D:/CCS/ccs/tools/compiler/ti-cgt-armllvm_4.0.4.LTS/lib" -Wl,--diag_wrap=off -Wl,--display_error_number -Wl,--warn_sections -Wl,--xml_link_info="example_linkInfo.xml" -Wl,--rom_model -o "example.out" $(ORDERED_OBJS)
	@echo 'Finished building target: "$@"'
	@echo ' '

# Other Targets
clean:
	-$(RM) $(GEN_MISC_FILES__QUOTED)$(GEN_FILES__QUOTED)$(EXE_OUTPUTS__QUOTED)
	-$(RM) "ti_msp_dl_config.o" "startup_mspm0g350x_ticlang.o" "main.o" "APP\Src\Task_Blue.o" "BSP\Src\Delay.o" "BSP\Src\OLED.o" "BSP\Src\Serial.o" "BSP\Src\Trace_BSP.o" "Device\Src\Blue.o" "Device\Src\DO_Device.o" "Device\Src\Key.o" "Device\Src\Serial_Packet.o" "Device\Src\Serial_Stream.o" "Utils\Src\FIFO.o" "Utils\Src\PID.o" "Utils\Src\SoftTimer.o" "Utils\Src\Trace.o" 
	-$(RM) "ti_msp_dl_config.d" "startup_mspm0g350x_ticlang.d" "main.d" "APP\Src\Task_Blue.d" "BSP\Src\Delay.d" "BSP\Src\OLED.d" "BSP\Src\Serial.d" "BSP\Src\Trace_BSP.d" "Device\Src\Blue.d" "Device\Src\DO_Device.d" "Device\Src\Key.d" "Device\Src\Serial_Packet.d" "Device\Src\Serial_Stream.d" "Utils\Src\FIFO.d" "Utils\Src\PID.d" "Utils\Src\SoftTimer.d" "Utils\Src\Trace.d" 
	-@echo ' '

.PHONY: all clean dependents
.SECONDARY:

-include ../makefile.targets

