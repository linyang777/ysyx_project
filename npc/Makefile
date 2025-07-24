
all:
	@echo "Write this Makefile by your self."

.PHONY:sim
sim: $(call git_commit, "sim RTL") waveform.vcd # DO NOT REMOVE THIS LINE!!!
	@echo "Write this Makefile by your self."
	@./obj_dir/V$(MODULE) +verilator+rand+reset+2

include ../Makefile
MODULE=alu

.PHONY:verilate
verilate: .stamp.verilate

.PHONY:build
build: obj_dir/Valu

.PHONY:waves
waves: waveform.vcd
	@echo
	@echo "### WAVES ###"
	gtkwave waveform.vcd

waveform.vcd: ./obj_dir/V$(MODULE)
	@true

./obj_dir/V$(MODULE): .stamp.verilate
	@echo
	@echo "### BUILDING SIM ###"
	make -C obj_dir -f V$(MODULE).mk V$(MODULE)

.stamp.verilate: ./vsrc/$(MODULE).sv ./csrc/tb_$(MODULE).cpp
	@echo
	@echo "### VERILATING ###"
	verilator -Wall --trace --x-assign unique --x-initial unique --cc ./vsrc/$(MODULE).sv --exe ./csrc/tb_$(MODULE).cpp
	@touch .stamp.verilate

.PHONY:lint
lint: $(MODULE).sv
	verilator --lint-only ./vsrc/$(MODULE).sv

.PHONY: clean
clean:
	rm -rf .stamp.*;
	rm -rf ./obj_dir
	rm -rf waveform.vcd
