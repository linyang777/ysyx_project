# 定义关键路径变量
VERILATOR := verilator
TOP_MODULE ?= top
VSRC_DIR := vsrc
CSRC_DIR := csrc
BUILD_DIR := obj_dir
WAVEFORM := waveform.vcd
FILE_NAME := tb_$(TOP_MODULE).cpp
 
# 默认目标
all:
	@echo "Usage: make sim    - Run simulation and generate waveform"
	@echo "       make clean  - Clean build artifacts"
 
# 仿真目标 (保留git追踪命令)
sim:
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
	@echo "[SIM] Starting simulation..."
	
	# 清理旧构建
	rm -rf $(BUILD_DIR) $(WAVEFORM)
	
	# 编译Verilog生成C++模型
	$(VERILATOR) --trace --cc -y $(VSRC_DIR) $(VSRC_DIR)/$(TOP_MODULE).sv \
		--exe $(CSRC_DIR)/$(FILE_NAME) --build
	
	# 运行仿真生成波形
	@echo "\n[SIM] Running simulation..."
	./$(BUILD_DIR)/V$(TOP_MODULE)
	
	# 自动打开波形 (可选)
	@echo "\n[SIM] Opening waveform..."
	gtkwave $(WAVEFORM) || true
 
# 清理构建产物
clean:
	rm -rf $(BUILD_DIR) $(WAVEFORM) *.vcd *.fst
 
# 包含上级Makefile配置
#///////////////////////////////////////////////////////////////////////////////////////////////////////
# 介入nvboard如下///////////////////////////////////////////////////////////////////////////////////////
TOPNAME ?= top
NXDC_FILES = constr/$(TOPNAME).nxdc	#约束文件路径
INC_PATH ?=	#?=的意义是，INC_PATH如果被未被定义，则为?=后的值，如果被定义过，则保持原来的值
 
VERILATOR_CFLAGS += -MMD --build -cc  \
				-O3 --x-assign fast --x-initial fast --noassert
BUILD = ./build
OBJ_DIR = $(BUILD)/obj_dir		#OBJ_DIR = ./build/obj_dir
BIN = $(BUILD)/$(TOPNAME)	#BIN = ./build/top
 
default: $(BIN)	#终极目标为default，依赖./build/top
 
$(shell mkdir -p $(BUILD))
 
# 约束文件
SRC_AUTO_BIND = $(abspath $(BUILD)/auto_bind.cpp)
$(SRC_AUTO_BIND): $(NXDC_FILES)
	python3 $(NVBOARD_HOME)/scripts/auto_pin_bind.py $^ $@
 
# 项目源文件
VSRCS = $(shell find $(abspath ./vsrc) -name "*.v" -or -name "*.sv")
# 在vsrc目录中寻找所有的.v文件，并保存在变量VSRCS中
CSRCS = $(shell find $(abspath ./csrc) -name "*.c" -or -name "*.cc" -or -name "*.cpp")
# 在csrc目录中寻找所有的.c/.cc/.cpp文件，并保存在变量CSRCS中
CSRCS += $(SRC_AUTO_BIND)
# 将auto_bind.cpp文件，追加在变量CSRCS中
 
# NVBoard的规则
include $(NVBOARD_HOME)/scripts/nvboard.mk
# 包含NVBoard相关Makelile规则
 
# Verilator的规则
INCFLAGS = $(addprefix -I, $(INC_PATH))
CXXFLAGS += $(INCFLAGS) -DTOP_NAME="\"V$(TOPNAME)\""
 
$(BIN): $(VSRCS) $(CSRCS) $(NVBOARD_ARCHIVE)
	@rm -rf $(OBJ_DIR) 
	$(VERILATOR) $(VERILATOR_CFLAGS) \
		--top-module $(TOPNAME) $^ \
		$(addprefix -CFLAGS , $(CXXFLAGS)) $(addprefix -LDFLAGS , $(LDFLAGS)) \
		--Mdir $(OBJ_DIR) --exe -o $(abspath $(BIN))
 
all_nvb: default
 
run_nvb: $(BIN)
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
	@$^
	
 
clean_nvb:
	rm -rf $(BUILD)
 
.PHONY: default all_nvb clean_nvb run_nvb



