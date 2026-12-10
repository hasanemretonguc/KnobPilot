# Desktop renderer for the knob UI (see sim_main.c).  make && ./run.sh script.txt
ROOT   := ../..
FW     := $(ROOT)/firmware
LVGL   := $(FW)/managed_components/lvgl__lvgl
IDF    ?= $(HOME)/esp/esp-idf
CJSON  := $(IDF)/components/json/cJSON
OUT    := build
CC     ?= cc
CFLAGS := -O1 -g -w -I. -Istubs -I$(OUT) -I$(LVGL) -I$(LVGL)/src -I$(FW)/main -I$(CJSON) \
          -DLV_CONF_KCONFIG_EXTERNAL_INCLUDE='"sdkconfig_sim.h"' -DLV_CONF_SKIP -DKNOBSIM=1

LV_SRC := $(shell find $(LVGL)/src -name '*.c')
LV_OBJ := $(patsubst $(LVGL)/src/%.c,$(OUT)/lv/%.o,$(LV_SRC))
APP_SRC := $(wildcard $(FW)/main/ui*.c) $(FW)/main/cat_frames.c $(FW)/main/bt_icons.c $(wildcard $(FW)/main/fonts/*.c) $(wildcard $(FW)/main/assets/*.c)
APP_OBJ := $(patsubst $(FW)/main/%.c,$(OUT)/app/%.o,$(APP_SRC))

knobsim: $(OUT)/sdkconfig_sim.h $(LV_OBJ) $(APP_OBJ) $(OUT)/sim_main.o $(OUT)/cJSON.o
	$(CC) -o $@ $(LV_OBJ) $(APP_OBJ) $(OUT)/sim_main.o $(OUT)/cJSON.o -lm

$(OUT)/sdkconfig_sim.h: $(FW)/build/config/sdkconfig.h
	@mkdir -p $(OUT)
	grep -vE 'CONFIG_LV_OS_FREERTOS|CONFIG_LV_USE_FREERTOS|CONFIG_LV_DRAW_SW_DRAW_UNIT_CNT|CONFIG_LV_BUILD_|CONFIG_LV_USE_DEMO|CONFIG_LV_USE_LOG' $< > $@
	echo '#define CONFIG_LV_OS_NONE 1' >> $@
	echo '#define CONFIG_LV_DRAW_SW_DRAW_UNIT_CNT 1' >> $@

$(OUT)/lv/%.o: $(LVGL)/src/%.c $(OUT)/sdkconfig_sim.h
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

$(OUT)/app/%.o: $(FW)/main/%.c $(OUT)/sdkconfig_sim.h $(wildcard $(FW)/main/*.h) $(wildcard $(FW)/main/styles/*.inc) $(wildcard $(FW)/main/*.inc)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT)/sim_main.o: sim_main.c $(OUT)/sdkconfig_sim.h
	$(CC) $(CFLAGS) -c $< -o $@
$(OUT)/cJSON.o: $(CJSON)/cJSON.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OUT) knobsim
.PHONY: clean
