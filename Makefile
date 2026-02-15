# Copyright (c) 2025 Cadence Design Systems. All rights reserved, worldwide.
#         _
#       c a d e n c e
#
# Author: Cristopher Villegas // ernesto@cadence.com
#
platform=$(PROJECT_ROOT)/hw/platform/*/*
components:=$(wildcard ${PROJECT_ROOT}/hw/*/*/*)
components:=$(filter-out $(wildcard $(platform)), $(components))
comp_clean:=$(addsuffix /lib, $(components))
VP_PATH=$(PROJECT_ROOT)/hw/platform/AutoSoC

.PHONY: help
help:
	@echo "Here comes help"

.PHONY: $(components)
$(components):
	@make -C $@ lib

.PHONY: lib
lib: $(components)
	@echo "All libraries compiled"

.PHONY: run
run: lib
	@make -C $(VP_PATH) run

.PHONY: clean
clean: 
	@rm -rf $(comp_clean)
