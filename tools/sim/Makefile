# Desktop renderer for the knob UI (see sim_main.c).  make && ./run.sh script.txt
ROOT   := ../..
FW     := $(ROOT)/firmware
LVGL   := $(FW)/managed_components/lvgl__lvgl
IDF    ?= $(HOME)/esp/esp-idf
CJSON  := $(IDF)/components/json/cJSON
LVOUT  := build
# make DEMO=1: knobsim-demo, with the page framework's sim-only demo page (#13, newpage.sh)
ifeq ($(DEMO),1)
OUT    := build-demo
BIN    := knobsim-demo
DEFS   := -DKP_DEMO_PAGE=1 -DCONFIG_KP_PORT_ICONS=1 -DCONFIG_KP_PORT_JOG=1 -DCONFIG_KP_PORT_HA=1 -DCONFIG_KP_PORT_PRINTER=1
else
OUT    := build
BIN    := knobsim
DEFS   := -DCONFIG_KP_PORT_ICONS=1 -DCONFIG_KP_PORT_JOG=1 -DCONFIG_KP_PORT_HA=1 -DCONFIG_KP_PORT_PRINTER=1
endif
CC     ?= cc
CFLAGS := -O1 -g -w -I. -Istubs -I$(LVOUT) -I$(LVGL) -I$(LVGL)/src -I$(FW)/main -I$(CJSON) \
          -DLV_CONF_KCONFIG_EXTERNAL_INCLUDE='"sdkconfig_sim.h"' -DLV_CONF_SKIP -DKNOBSIM=1 $(DEFS)

LV_SRC := $(shell find $(LVGL)/src -name '*.c')
LV_OBJ := $(patsubst $(LVGL)/src/%.c,$(LVOUT)/lv/%.o,$(LV_SRC))
APP_SRC := $(wildcard $(FW)/main/ui*.c) $(FW)/main/cat_frames.c $(FW)/main/bt_icons.c $(wildcard $(FW)/main/fonts/*.c) $(wildcard $(FW)/main/assets/*.c)
APP_OBJ := $(patsubst $(FW)/main/%.c,$(OUT)/app/%.o,$(APP_SRC))

$(BIN): $(LVOUT)/sdkconfig_sim.h $(LV_OBJ) $(APP_OBJ) $(OUT)/sim_main.o $(OUT)/cJSON.o
	$(CC) -o $@ $(LV_OBJ) $(APP_OBJ) $(OUT)/sim_main.o $(OUT)/cJSON.o -lm

$(LVOUT)/sdkconfig_sim.h: $(FW)/build/config/sdkconfig.h
	@mkdir -p $(LVOUT)
	grep -vE 'CONFIG_LV_OS_FREERTOS|CONFIG_LV_USE_FREERTOS|CONFIG_LV_DRAW_SW_DRAW_UNIT_CNT|CONFIG_LV_BUILD_|CONFIG_LV_USE_DEMO|CONFIG_LV_USE_LOG' $< > $@
	echo '#define CONFIG_LV_OS_NONE 1' >> $@
	echo '#define CONFIG_LV_DRAW_SW_DRAW_UNIT_CNT 1' >> $@

$(LVOUT)/lv/%.o: $(LVGL)/src/%.c $(LVOUT)/sdkconfig_sim.h
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

$(OUT)/app/%.o: $(FW)/main/%.c $(LVOUT)/sdkconfig_sim.h $(wildcard $(FW)/main/*.h) $(wildcard $(FW)/main/styles/*.inc) $(wildcard $(FW)/main/*.inc) $(wildcard $(FW)/main/ports/*.inc)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT)/sim_main.o: sim_main.c $(LVOUT)/sdkconfig_sim.h
	@mkdir -p $(OUT)
	$(CC) $(CFLAGS) -c $< -o $@
$(OUT)/cJSON.o: $(CJSON)/cJSON.c
	@mkdir -p $(OUT)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build build-demo knobsim knobsim-demo
.PHONY: clean
