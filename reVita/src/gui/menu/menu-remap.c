#include <vitasdkkern.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "../../common.h"
#include "../../remap.h"
#include "../../fio/settings.h"
#include "../../fio/theme.h"
#include "../renderer.h"
#include "../rendererv.h"
#include "../gui.h"
#include "menu.h"

#define NEW_RULE_IDX        -3

struct RemapRule ui_ruleEdited; //Rule currently edited
int ui_ruleEditedIdx; //Index of Rule currently edited
static uint8_t ui_ruleEditedTriggerIdx;
static bool ui_ruleEditedSetExtraTriggerAfterThis;


void onBuild_remap(Menu* m);
static RemapAction* currentTriggerClause(void){
	return remap_ruleTrigger(&ui_ruleEdited, ui_ruleEditedTriggerIdx);
}
static bool canAppendTriggerClause(void){
	return ui_ruleEdited.triggerNum < REMAP_TRIGGER_MAX;
}
static bool hasNextTriggerClause(void){
	return ui_ruleEditedTriggerIdx + 1 < ui_ruleEdited.triggerNum;
}
void remap_menu_appendTriggerClause(void){
	if (!canAppendTriggerClause())
		return;
	ui_ruleEditedTriggerIdx++;
	ui_ruleEdited.triggerNum++;
	*currentTriggerClause() = (RemapAction){0};
	ui_ruleEditedSetExtraTriggerAfterThis = false;
}
static enum MENU_ID nextAfterTriggerClause(void){
	return (hasNextTriggerClause() || (ui_ruleEditedSetExtraTriggerAfterThis && canAppendTriggerClause())) ?
		MENU_REMAP_TRIGGER_TYPE_ID : MENU_REMAP_EMU_TYPE_ID;
}
static void commitDraftRule(void){
	if (ui_ruleEditedIdx >= 0) 
		profile.remaps[ui_ruleEditedIdx] = ui_ruleEdited;
	else
		profile_addRemapRule(ui_ruleEdited);
}
void generateRemapActionName(char* str, struct RemapAction* ra){
	bool front  = false;
	switch (ra->type){
		case REMAP_TYPE_BUTTON: gui_generateBtnComboName(str, ra->param.btn, 6);
			break;
		case REMAP_TYPE_LEFT_ANALOG:
		case REMAP_TYPE_LEFT_ANALOG_DIGITAL:
			switch (ra->action){
				case REMAP_ANALOG_UP:    strcat(str, "$U"); break;
				case REMAP_ANALOG_DOWN:  strcat(str, "$D"); break;
				case REMAP_ANALOG_LEFT:  strcat(str, "$L"); break;
				case REMAP_ANALOG_RIGHT: strcat(str, "$R"); break;
				default: break;
			}
			break;
		case REMAP_TYPE_RIGHT_ANALOG:
		case REMAP_TYPE_RIGHT_ANALOG_DIGITAL:
			switch (ra->action){
				case REMAP_ANALOG_UP:    strcat(str, "$u"); break;
				case REMAP_ANALOG_DOWN:  strcat(str, "$d"); break;
				case REMAP_ANALOG_LEFT:  strcat(str, "$l"); break;
				case REMAP_ANALOG_RIGHT: strcat(str, "$r"); break;
				default: break;
			}
			break;
		case REMAP_TYPE_FRONT_TOUCH_POINT:
		case REMAP_TYPE_FRONT_TOUCH_ZONE:
			front = true;
		case REMAP_TYPE_BACK_TOUCH_ZONE:
		case REMAP_TYPE_BACK_TOUCH_POINT:
			strcat(str, front ? "$F" : "$B");
			switch (ra->action){
				case REMAP_TOUCH_ZONE_L:           strcat(str, "$i$1"); break;
				case REMAP_TOUCH_ZONE_R:           strcat(str, "$i$2"); break;
				case REMAP_TOUCH_ZONE_TL:          strcat(str, "$i$3"); break;
				case REMAP_TOUCH_ZONE_TR:          strcat(str, "$i$4"); break;
				case REMAP_TOUCH_ZONE_BL:          strcat(str, "$i$5"); break;
				case REMAP_TOUCH_ZONE_BR:          strcat(str, "$i$6"); break;
				case REMAP_TOUCH_ZONE_CENTER:      strcat(str, "$i$7"); break;
				case REMAP_TOUCH_ZONE_FULL:        strcat(str, "$i$8"); break;
				case REMAP_TOUCH_CUSTOM:           strcat(str, "$i"); break;
				case REMAP_TOUCH_SWIPE:
					strcat(str, "$j");
					if (ra->waitSwipe)
						strcat(str, " [W]");
					break;
				case REMAP_TOUCH_SWIPE_SMART_DPAD: strcat(str, "$j$x"); break;
				case REMAP_TOUCH_SWIPE_SMART_L:    strcat(str, "$j$U"); break;
				case REMAP_TOUCH_SWIPE_SMART_R:    strcat(str, "$j$u"); break;
				default: break;
			}
			break;
		case REMAP_TYPE_GYROSCOPE:
			switch (ra->action){
				case REMAP_GYRO_SIM_LEFT:		strcat(str, "$Y$q"); break;
				case REMAP_GYRO_SIM_RIGHT:		strcat(str, "$Y$e"); break;
				case REMAP_GYRO_SIM_UP:			strcat(str, "$Y$w"); break;
				case REMAP_GYRO_SIM_DOWN:		strcat(str, "$Y$s"); break;
				case REMAP_GYRO_SIM_ROLL_LEFT:	strcat(str, "$Y$Q"); break;
				case REMAP_GYRO_SIM_ROLL_RIGHT:	strcat(str, "$Y$E"); break;
				case REMAP_GYRO_LEFT:  			strcat(str, "$Z$q"); break;
				case REMAP_GYRO_RIGHT: 			strcat(str, "$Z$e"); break;
				case REMAP_GYRO_UP:    			strcat(str, "$Z$w"); break;
				case REMAP_GYRO_DOWN:  			strcat(str, "$Z$s"); break;
				case REMAP_GYRO_ROLL_LEFT:  	strcat(str, "$Z$Q"); break;
				case REMAP_GYRO_ROLL_RIGHT: 	strcat(str, "$Z$E"); break;
				default: break;
			}
			break;
		case REMAP_TYPE_SYSACTIONS: strcat(str, "$!");
			switch (ra->action){
				case REMAP_SYS_RESET_SOFT:  	strcat(str, "软重启"); break;
				case REMAP_SYS_RESET_COLD: 		strcat(str, "重启"); break;
				case REMAP_SYS_STANDBY:    		strcat(str, "关机"); break;
				case REMAP_SYS_SUSPEND:  		strcat(str, "待机"); break;
				case REMAP_SYS_DISPLAY_OFF: 	strcat(str, "关闭屏幕"); break;
				case REMAP_SYS_KILL: 			strcat(str, "结束应用"); break;
				case REMAP_SYS_BRIGHTNESS_INC: 	strcat(str, "亮度 +"); break;
				case REMAP_SYS_BRIGHTNESS_DEC: 	strcat(str, "亮度 -"); break;
				case REMAP_SYS_TOGGLE_SECONDARY:strcat(str, "切换副配置"); break;
				case REMAP_SYS_SAVE_BACKUP: 	strcat(str, "存档备份"); break;
				case REMAP_SYS_SAVE_RESTORE: 	strcat(str, "存档还原"); break;
				case REMAP_SYS_SAVE_DELETE: 	strcat(str, "存档删除备份"); break;
				case REMAP_SYS_CALIBRATE_MOTION:strcat(str, "校准体感"); break;
				default: break;
			}
			break;
		case REMAP_TYPE_REMAPSV_ACTIONS: strcat(str, "$c ");
			for(int i = 0; i < menus[MENU_REMAP_EMU_REMAPSV_ID]->num; i++){
				if (menus[MENU_REMAP_EMU_REMAPSV_ID]->entries[i].dataUint == ra->action){
					strcat(str, menus[MENU_REMAP_EMU_REMAPSV_ID]->entries[i].name);
				}
			}
			break;
		case REMAP_TYPE_ICON_ACTIONS:
			switch (ra->action){
				case REMAP_ICON_DRAW: {
					strcat(str, "绘制图标 $");
					char iconDraw[2];
					iconDraw[0] = (char)((uint8_t)ra->param.btn);
					iconDraw[1] = '\0';
					strcat(str, iconDraw);
					char iconDrawPos[16];
					snprintf(iconDrawPos, sizeof(iconDrawPos), " @%u,%u", ra->param.tPoint.x, ra->param.tPoint.y);
					strcat(str, iconDrawPos);
					break;
				}
				case REMAP_ICON_REMOVE: {
					strcat(str, "删除图标 $");
					char iconRemove[2];
					iconRemove[0] = (char)((uint8_t)ra->param.btn);
					iconRemove[1] = '\0';
					strcat(str, iconRemove);
					break;
				}
				case REMAP_ICON_REMOVE_ALL: strcat(str, "删除全部图标"); break;
				default: break;
			}
			break;
		case REMAP_TYPE_DISABLED: strcat(str, "$%");
			break;
		default: break;
	}
}

static void generateRemapTriggerName(char* str, struct RemapRule* rule){
	generateRemapActionName(str, &rule->trigger);
	for (int t = 1; t < rule->triggerNum && t < REMAP_TRIGGER_MAX; t++){
		strcat(str, " + ");
		generateRemapActionName(str, remap_ruleTrigger(rule, t));
	}
}

void generateRemapRuleName(char* str, struct RemapRule* rule){
	str[0] = '\0';
    strcat(str, rule->propagate ? "P " : " ");
    strcat(str, (rule->release && rule->trigger.type != REMAP_TYPE_GYROSCOPE) ? "R " : " ");
	generateRemapTriggerName(str, rule);
	strcat(str, "->");
	generateRemapActionName(str, &rule->emu);
}

#define REMAP_TRIGGER_EXTRA_AFTER_THIS  UINT32_MAX

static void onDrawEntry_triggerExtraAfterThis(int x, int y, MenuEntry* me, bool isSelected, bool hasHeaders){
	if (me->dataUint != REMAP_TRIGGER_EXTRA_AFTER_THIS)
		return;
	if (ui_ruleEditedSetExtraTriggerAfterThis)
		rendererv_setColor(theme[COLOR_CURSOR_HEADER]);
	else
		gui_setColor(isSelected, 1);
	rendererv_drawString(x, y, me->name);
	if (!canAppendTriggerClause())
		gui_drawStringFRight(0, y, "最大");
	else if (ui_ruleEditedSetExtraTriggerAfterThis)
		rendererv_setColor(theme[COLOR_CURSOR_HEADER]);
	else
		gui_setColor(isSelected, 1);
	gui_drawStringFRight(0, y, ui_ruleEditedSetExtraTriggerAfterThis ? "开" : "关");
}

enum ICON_PICKER_ROW{
	ICON_PICKER_ICON = 0,
	ICON_PICKER_COLOR_MODE,
	ICON_PICKER_X,
	ICON_PICKER_Y,
};

static const ICON_ID iconPickerIds[] = {
	ICON_BTN_CROSS,
	ICON_BTN_CIRCLE,
	ICON_BTN_TRIANGLE,
	ICON_BTN_SQUARE,
	ICON_BTN_START,
	ICON_BTN_SELECT,
	ICON_BTN_L1,
	ICON_BTN_R1,
	ICON_BTN_L2,
	ICON_BTN_R2,
	ICON_BTN_L3,
	ICON_BTN_R3,
	ICON_BTN_UP,
	ICON_BTN_DONW,
	ICON_BTN_LEFT,
	ICON_BTN_RIGHT,
};

static int iconPickerIndexOf(ICON_ID icon){
	for (int i = 0; i < SIZE(iconPickerIds); i++)
		if (iconPickerIds[i] == icon)
			return i;
	return 0;
}

static ICON_ID iconPickerStep(ICON_ID icon, int delta){
	int idx = iconPickerIndexOf(icon);
	idx = (idx + delta + SIZE(iconPickerIds)) % SIZE(iconPickerIds);
	return iconPickerIds[idx];
}

static struct MenuEntry menu_remap_trigger_type_press_entries[] = {
	(MenuEntry){.name = "按键", .desc = "触发：按下该键时", 				.icn = ICON_BTN_CROSS, 		.dataUint = REMAP_TYPE_BUTTON},
	(MenuEntry){.name = "左摇杆", .desc = "触发：左摇杆推到底时", 	.icn = ICON_LS_UP, 			.dataUint = REMAP_TYPE_LEFT_ANALOG},
	(MenuEntry){.name = "右摇杆", .desc = "触发：右摇杆推到底时", 	.icn = ICON_RS_UP, 			.dataUint = REMAP_TYPE_RIGHT_ANALOG},
	(MenuEntry){.name = "触摸 - 正面", .desc = "触发：按下前触摸板时", 	.icn = ICON_FT, 			.dataUint = REMAP_TYPE_FRONT_TOUCH_ZONE},
	(MenuEntry){.name = "触摸 - 背面", .desc = "触发：按下后触摸板时", 	.icn = ICON_BT, 			.dataUint = REMAP_TYPE_BACK_TOUCH_ZONE},
	(MenuEntry){.name = "陀螺仪", .desc = "触发：做出陀螺仪动作时", 				.icn = ICON_GY_ROLLLEFT, 	.dataUint = REMAP_TYPE_GYROSCOPE},
	(MenuEntry){.name = "此后设额外触发", .desc = "再追加一个同时生效的触发", .dataUint = REMAP_TRIGGER_EXTRA_AFTER_THIS, .onDraw = onDrawEntry_triggerExtraAfterThis, .icn = ICON_NULL}
};
static struct MenuEntry menu_remap_trigger_type_release_entries[] = {
	(MenuEntry){.name = "松开按键", .desc = "触发：松开该键时", 		.icn = ICON_BTN_CROSS, 		.dataUint = REMAP_TYPE_BUTTON},
	(MenuEntry){.name = "松开左摇杆", .desc = "触发：左摇杆回中时", .icn = ICON_LS_UP, 			.dataUint = REMAP_TYPE_LEFT_ANALOG},
	(MenuEntry){.name = "松开右摇杆", .desc = "触发：右摇杆回中时", .icn = ICON_RS_UP, 			.dataUint = REMAP_TYPE_RIGHT_ANALOG},
	(MenuEntry){.name = "松开触摸 - 正面", .desc = "触发：松开前触摸板时", .icn = ICON_FT, 			.dataUint = REMAP_TYPE_FRONT_TOUCH_ZONE},
	(MenuEntry){.name = "松开触摸 - 背面", .desc = "触发：松开后触摸板时", .icn = ICON_BT, 			.dataUint = REMAP_TYPE_BACK_TOUCH_ZONE},
	(MenuEntry){.name = "此后设额外触发", .desc = "再追加一个同时生效的触发", .dataUint = REMAP_TRIGGER_EXTRA_AFTER_THIS, .onDraw = onDrawEntry_triggerExtraAfterThis, .icn = ICON_NULL}
};

static struct Menu menu_remap_trigger_type;

static void refreshTriggerTypeNames(){
	if (ui_ruleEdited.release){
		menu_remap_trigger_type.entries = menu_remap_trigger_type_release_entries;
		menu_remap_trigger_type.num = SIZE(menu_remap_trigger_type_release_entries);
	} else {
		menu_remap_trigger_type.entries = menu_remap_trigger_type_press_entries;
		menu_remap_trigger_type.num = SIZE(menu_remap_trigger_type_press_entries);
	}
}

static void setMenuIndexByData(enum MENU_ID id, uint32_t data){
	Menu* menu = menus[id];
	menu->idx = 0;
	for (int i = 0; i < menu->num; i++){
		if (menu->entries[i].type != HEADER_TYPE && menu->entries[i].dataUint == data){
			menu->idx = i;
			return;
		}
	}
}

static void setButtonMenuIndex(uint32_t buttons){
	Menu* menu = menus[MENU_PICK_BUTTON_ID];
	menu->idx = 0;
	for (int i = 0; i < menu->num; i++){
		if (btn_has(buttons, menu->entries[i].dataUint)){
			menu->idx = i;
			return;
		}
	}
}

static void prepareTriggerTypeMenu(void){
	refreshTriggerTypeNames();
	setMenuIndexByData(MENU_REMAP_TRIGGER_TYPE_ID, currentTriggerClause()->type);
}

static void prepareEmuTypeMenu(void){
	setMenuIndexByData(MENU_REMAP_EMU_TYPE_ID, ui_ruleEdited.emu.type);
}

bool remap_menu_advanceTriggerClause(void){
	if (hasNextTriggerClause()){
		ui_ruleEditedTriggerIdx++;
		ui_ruleEditedSetExtraTriggerAfterThis = hasNextTriggerClause();
		prepareTriggerTypeMenu();
		return true;
	}
	if (ui_ruleEditedSetExtraTriggerAfterThis && canAppendTriggerClause()){
		remap_menu_appendTriggerClause();
		prepareTriggerTypeMenu();
		return true;
	}
	return false;
}

void onButton_remap(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_CROSS:
			if (gui_getEntry()->dataUint != NEW_RULE_IDX && gui_getEntry()->dataUint >= 0 && gui_getEntry()->dataUint < profile.remapsNum){
				ui_ruleEdited = profile.remaps[gui_getEntry()->dataUint];
				if (ui_ruleEdited.trigger.type == REMAP_TYPE_GYROSCOPE)
					ui_ruleEdited.release = false;
				if (ui_ruleEdited.triggerNum < 1)
					ui_ruleEdited.triggerNum = 1;
				ui_ruleEditedIdx = gui_getEntry()->dataUint;
			} else {
				ui_ruleEditedIdx = -1;
			}
			ui_ruleEditedTriggerIdx = 0;
			ui_ruleEditedSetExtraTriggerAfterThis = hasNextTriggerClause();
			prepareTriggerTypeMenu();
			gui_openMenu(MENU_REMAP_TRIGGER_TYPE_ID); 
			break;
		case SCE_CTRL_SQUARE:
			if (gui_getEntry()->dataUint != NEW_RULE_IDX)
				profile.remaps[gui_getEntry()->dataUint].disabled = !profile.remaps[gui_getEntry()->dataUint].disabled;
			break;
		case SCE_CTRL_TRIANGLE:
			if (gui_getEntry()->dataUint != NEW_RULE_IDX){
				profile.remaps[gui_getEntry()->dataUint].propagate = !profile.remaps[gui_getEntry()->dataUint].propagate;
				gui_menu->onBuild(gui_menu);
			}
			break;
		case SCE_CTRL_R1:
			if (gui_getEntry()->dataUint != NEW_RULE_IDX){
				profile.remaps[gui_getEntry()->dataUint].turbo =
					(profile.remaps[gui_getEntry()->dataUint].turbo + 1) % 4;
				gui_menu->onBuild(gui_menu);
			}
			break;
		case SCE_CTRL_L1:
			if (gui_getEntry()->dataUint != NEW_RULE_IDX){
				FLIP(profile.remaps[gui_getEntry()->dataUint].sticky);
				gui_menu->onBuild(gui_menu);
			}
			break;
		case SCE_CTRL_SELECT:
			if (gui_getEntry()->dataUint != NEW_RULE_IDX){
				profile_removeRemapRule(gui_getEntry()->dataUint);
				gui_menu->onBuild(gui_menu);
			}
			break;
		default: onButton_generic(btn);
	}
}
void onButton_remapTriggerType(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_LEFT:
		case SCE_CTRL_RIGHT:
			if (gui_getEntry()->dataUint == REMAP_TRIGGER_EXTRA_AFTER_THIS && canAppendTriggerClause())
				ui_ruleEditedSetExtraTriggerAfterThis = !ui_ruleEditedSetExtraTriggerAfterThis;
			break;
		case SCE_CTRL_TRIANGLE:
			if (canAppendTriggerClause())
				ui_ruleEditedSetExtraTriggerAfterThis = !ui_ruleEditedSetExtraTriggerAfterThis;
			break;
		case SCE_CTRL_SQUARE:
			if (gui_getEntry()->dataUint != REMAP_TYPE_GYROSCOPE && gui_getEntry()->dataUint != REMAP_TRIGGER_EXTRA_AFTER_THIS){
				FLIP(ui_ruleEdited.release);
				refreshTriggerTypeNames();
			}
			break;
		case SCE_CTRL_CROSS: {
			if (gui_getEntry()->dataUint == REMAP_TRIGGER_EXTRA_AFTER_THIS){
				if (canAppendTriggerClause())
					ui_ruleEditedSetExtraTriggerAfterThis = !ui_ruleEditedSetExtraTriggerAfterThis;
				break;
			}
			RemapAction* clause = currentTriggerClause();
			enum REMAP_ACTION_TYPE prevType = clause->type;
			clause->type = gui_getEntry()->dataUint;
			if (clause->type == REMAP_TYPE_GYROSCOPE)
				ui_ruleEdited.release = false;
			if (clause->type == REMAP_TYPE_BUTTON && prevType != REMAP_TYPE_BUTTON)
				clause->param.btn = 0;
			prepareEmuTypeMenu();
			switch(gui_getEntry()->dataUint){
				case REMAP_TYPE_BUTTON:
					setButtonMenuIndex(clause->param.btn);
					gui_openMenuSmartPtr(MENU_PICK_BUTTON_ID,
						gui_menu->id, nextAfterTriggerClause(), &clause->param.btn); break;
				case REMAP_TYPE_LEFT_ANALOG:
					setMenuIndexByData(MENU_PICK_ANALOG_LEFT_ID, clause->action);
					gui_openMenuSmartPtr(MENU_PICK_ANALOG_LEFT_ID,
						gui_menu->id, nextAfterTriggerClause(), &clause->action); break;
				case REMAP_TYPE_RIGHT_ANALOG:
					setMenuIndexByData(MENU_PICK_ANALOG_RIGHT_ID, clause->action);
					gui_openMenuSmartPtr(MENU_PICK_ANALOG_RIGHT_ID,
						gui_menu->id, nextAfterTriggerClause(), &clause->action); break;
				case REMAP_TYPE_FRONT_TOUCH_ZONE:
					setMenuIndexByData(MENU_REMAP_TRIGGER_TOUCH_FRONT_ID, clause->action);
					gui_openMenuSmart(MENU_REMAP_TRIGGER_TOUCH_FRONT_ID, gui_menu->id, nextAfterTriggerClause()); break;
				case REMAP_TYPE_BACK_TOUCH_ZONE:
					setMenuIndexByData(MENU_REMAP_TRIGGER_TOUCH_BACK_ID, clause->action);
					gui_openMenuSmart(MENU_REMAP_TRIGGER_TOUCH_BACK_ID, gui_menu->id, nextAfterTriggerClause()); break;
				case REMAP_TYPE_GYROSCOPE:
					setMenuIndexByData(MENU_REMAP_TRIGGER_GYRO_ID, clause->action);
					gui_openMenuSmart(MENU_REMAP_TRIGGER_GYRO_ID, gui_menu->id, nextAfterTriggerClause()); break;
			};
			break;
		}
		default: onButton_generic(btn);
	}
}
void onButton_remapTriggerTouch(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_CROSS: {
			RemapAction* clause = currentTriggerClause();
			clause->action = gui_getEntry()->dataUint;
			if (gui_getEntry()->dataUint == REMAP_TOUCH_CUSTOM){
				menus[MENU_PICK_TOUCH_ZONE_ID]->idx = 0;
				gui_openMenuSmartPtr(MENU_PICK_TOUCH_ZONE_ID, gui_menu->id, nextAfterTriggerClause(), clause);
				break;
			}
			//ToDo Set custom touch zones here
			if (remap_menu_advanceTriggerClause()){
				gui_openMenu(MENU_REMAP_TRIGGER_TYPE_ID);
			} else {
				prepareEmuTypeMenu();
				gui_openMenu(MENU_REMAP_EMU_TYPE_ID);
			}
			break;
		}
		default: onButton_generic(btn);
	}
}

void onButton_remapTriggerGyro(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_CROSS: {
			RemapAction* clause = currentTriggerClause();
			clause->action = gui_getEntry()->dataUint;
			if (remap_menu_advanceTriggerClause()){
				gui_openMenu(MENU_REMAP_TRIGGER_TYPE_ID);
			} else {
				prepareEmuTypeMenu();
				gui_openMenu(MENU_REMAP_EMU_TYPE_ID);
			}
			break;
		}
		default: onButton_generic(btn);
	}
}
void onButton_remapEmuType(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_CROSS: {
			enum REMAP_ACTION_TYPE prevType = ui_ruleEdited.emu.type;
			ui_ruleEdited.emu.type = gui_getEntry()->dataUint;
			if (ui_ruleEdited.emu.type == REMAP_TYPE_BUTTON && prevType != REMAP_TYPE_BUTTON)
				ui_ruleEdited.emu.param.btn = 0;
			switch(gui_getEntry()->dataUint){
				case REMAP_TYPE_BUTTON: 
					setButtonMenuIndex(ui_ruleEdited.emu.param.btn);
					gui_openMenuSmartPtr(MENU_PICK_BUTTON_ID, 
						gui_menu->id, MENU_REMAP_ID, &ui_ruleEdited.emu.param.btn); 
					break;
				case REMAP_TYPE_LEFT_ANALOG:
				case REMAP_TYPE_LEFT_ANALOG_DIGITAL:
					setMenuIndexByData(MENU_PICK_ANALOG_LEFT_ID, ui_ruleEdited.emu.action);
					gui_openMenuSmartPtr(MENU_PICK_ANALOG_LEFT_ID,
						gui_menu->id, MENU_REMAP_ID, &ui_ruleEdited.emu.action); 
					break;
				case REMAP_TYPE_RIGHT_ANALOG:
				case REMAP_TYPE_RIGHT_ANALOG_DIGITAL: 
					setMenuIndexByData(MENU_PICK_ANALOG_RIGHT_ID, ui_ruleEdited.emu.action);
					gui_openMenuSmartPtr(MENU_PICK_ANALOG_RIGHT_ID,
						gui_menu->id, MENU_REMAP_ID, &ui_ruleEdited.emu.action); 
					break;
				case REMAP_TYPE_FRONT_TOUCH_POINT:
					setMenuIndexByData(MENU_REMAP_EMU_TOUCH_FRONT_ID, ui_ruleEdited.emu.action);
					gui_openMenu(MENU_REMAP_EMU_TOUCH_FRONT_ID); break;
				case REMAP_TYPE_BACK_TOUCH_POINT:
					setMenuIndexByData(MENU_REMAP_EMU_TOUCH_BACK_ID, ui_ruleEdited.emu.action);
					gui_openMenu(MENU_REMAP_EMU_TOUCH_BACK_ID); break;
				case REMAP_TYPE_SYSACTIONS:
					setMenuIndexByData(MENU_REMAP_EMU_SYSACTIONS_ID, ui_ruleEdited.emu.action);
					gui_openMenu(MENU_REMAP_EMU_SYSACTIONS_ID); break;
				case REMAP_TYPE_ICON_ACTIONS:
					if (ui_ruleEdited.emu.param.colorMode == 0)
						ui_ruleEdited.emu.param.colorMode = 1;
					setMenuIndexByData(MENU_REMAP_EMU_ICON_ACTIONS_ID, ui_ruleEdited.emu.action);
					gui_openMenu(MENU_REMAP_EMU_ICON_ACTIONS_ID); break;
				case REMAP_TYPE_REMAPSV_ACTIONS:
					setMenuIndexByData(MENU_REMAP_EMU_REMAPSV_ID, ui_ruleEdited.emu.action);
					gui_openMenu(MENU_REMAP_EMU_REMAPSV_ID); break;
				case REMAP_TYPE_DISABLED: 
					commitDraftRule();
					gui_openMenu(MENU_REMAP_ID);
					break;
			};
			break;
		}
		default: onButton_generic(btn);
	}
}
void onButton_remapEmuTouch(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_CROSS:
			ui_ruleEdited.emu.action = gui_getEntry()->dataUint;
			if (gui_getEntry()->dataUint == REMAP_TOUCH_CUSTOM || 
					gui_getEntry()->dataUint == REMAP_TOUCH_SWIPE_SMART_DPAD || 
					gui_getEntry()->dataUint == REMAP_TOUCH_SWIPE_SMART_L || 
					gui_getEntry()->dataUint == REMAP_TOUCH_SWIPE_SMART_R){
				menus[MENU_PICK_TOUCH_POINT_ID]->idx = 0;
				gui_openMenuSmartPtr(MENU_PICK_TOUCH_POINT_ID, gui_menu->id, MENU_REMAP_ID, &ui_ruleEdited.emu);
				break;
			} else if (gui_getEntry()->dataUint == REMAP_TOUCH_SWIPE){
				menus[MENU_PICK_TOUCH_SWIPE_ID]->idx = 0;
				gui_openMenuSmartPtr(MENU_PICK_TOUCH_SWIPE_ID, gui_menu->id, MENU_REMAP_ID, &ui_ruleEdited.emu);
				break;
			}
			commitDraftRule();
			gui_openMenu(MENU_REMAP_ID);
			break;
		default: onButton_generic(btn);
	}
}

void onButton_remapEmuActions(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_CROSS:
			ui_ruleEdited.emu.action = gui_getEntry()->dataUint;
			commitDraftRule();
			gui_openMenu(MENU_REMAP_ID);
			break;
		default: onButton_generic(btn);
	}
}

static void commitIconRule(){
	commitDraftRule();
}

void onButton_remapEmuIconActions(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_CROSS:
			if (ui_ruleEdited.emu.param.btn == ICON_NULL)
				ui_ruleEdited.emu.param.btn = ICON_BTN_CROSS;
			if (ui_ruleEdited.emu.param.colorMode == 0)
				ui_ruleEdited.emu.param.colorMode = 1;
			ui_ruleEdited.emu.action = gui_getEntry()->dataUint;
			switch (ui_ruleEdited.emu.action){
				case REMAP_ICON_DRAW:
					menus[MENU_REMAP_EMU_ICON_DRAW_ID]->idx = 0;
					gui_openMenuSmartPtr(MENU_REMAP_EMU_ICON_DRAW_ID, gui_menu->id, MENU_REMAP_ID, &ui_ruleEdited.emu);
					break;
				case REMAP_ICON_REMOVE:
					menus[MENU_REMAP_EMU_ICON_REMOVE_ID]->idx = 0;
					gui_openMenuSmartPtr(MENU_REMAP_EMU_ICON_REMOVE_ID, gui_menu->id, MENU_REMAP_ID, &ui_ruleEdited.emu);
					break;
				case REMAP_ICON_REMOVE_ALL:
					commitIconRule();
					gui_openMenu(MENU_REMAP_ID);
					break;
				default: break;
			}
			break;
		default: onButton_generic(btn);
	}
}

static void onInput_remapEmuIconDraw(SceCtrlData *ctrl){
	RemapAction* ra = gui_menu->dataPtr;
	int step = 1 + btn_has(ctrl->buttons, SCE_CTRL_L1) + btn_has(ctrl->buttons, SCE_CTRL_R1);
	if (abs((int)ctrl->lx - 127) > 30)
		ra->param.tPoint.x = clamp(ra->param.tPoint.x + ((int)ctrl->lx - 127) * step / 8, 0, max(0, (int)fbWidth - ICON_W));
	if (abs((int)ctrl->ly - 127) > 30)
		ra->param.tPoint.y = clamp(ra->param.tPoint.y + ((int)ctrl->ly - 127) * step / 8, 0, max(0, (int)fbHeight - ICON_H));
}

static void onButton_remapEmuIconDraw(uint32_t btn){
	RemapAction* ra = gui_menu->dataPtr;
	switch (btn) {
		case SCE_CTRL_CROSS:
			commitIconRule();
			gui_openMenuNext();
			break;
		case SCE_CTRL_CIRCLE:
			gui_openMenuPrev();
			break;
		case SCE_CTRL_LEFT:
		case SCE_CTRL_RIGHT:
			switch (gui_getEntry()->dataUint){
				case ICON_PICKER_ICON:
					ra->param.btn = iconPickerStep((ICON_ID)ra->param.btn, btn == SCE_CTRL_RIGHT ? 1 : -1);
					break;
				case ICON_PICKER_COLOR_MODE:
					ra->param.colorMode = ra->param.colorMode == 2 ? 1 : 2;
					break;
				case ICON_PICKER_X:
					ra->param.tPoint.x = clamp(ra->param.tPoint.x + (btn == SCE_CTRL_RIGHT ? 1 : -1), 0, max(0, (int)fbWidth - ICON_W));
					break;
				case ICON_PICKER_Y:
					ra->param.tPoint.y = clamp(ra->param.tPoint.y + (btn == SCE_CTRL_RIGHT ? 1 : -1), 0, max(0, (int)fbHeight - ICON_H));
					break;
			}
			break;
		default: onButton_generic(btn);
	}
}

static void onDraw_remapEmuIconDraw(uint menuY){
	int y = menuY;
	int ii = gui_calcStartingIndex(gui_menu->idx, gui_menu->num, gui_lines, BOTTOM_OFFSET);
	RemapAction* ra = gui_menu->dataPtr;
	for (int i = ii; i < min(ii + gui_lines, gui_menu->num); i++) {
		uint32_t id = gui_menu->entries[i].dataUint;
		gui_setColor(i == gui_menu->idx, 1);
		rendererv_drawString(L_2, y += CHA_H, gui_menu->entries[i].name);
		switch (id){
			case ICON_PICKER_ICON:
				gui_drawIconAtVFBMode((ICON_ID)ra->param.btn, UI_WIDTH - ICON_W - L_1, y, ra->param.colorMode);
				break;
			case ICON_PICKER_COLOR_MODE:
				gui_drawStringFRight(0, y, "模式 %u", ra->param.colorMode == 2 ? 2 : 1);
				break;
			case ICON_PICKER_X:
				gui_drawStringFRight(0, y, "%u", ra->param.tPoint.x);
				break;
			case ICON_PICKER_Y:
				gui_drawStringFRight(0, y, "%u", ra->param.tPoint.y);
				break;
		}
	}
	gui_drawFullScroll(ii > 0, ii + gui_lines < gui_menu->num, ((float)gui_menu->idx) / (gui_menu->num - 1));
}

static void onDrawFB_remapEmuIconDraw(){
	RemapAction* ra = gui_menu->dataPtr;
	gui_drawIconAtFBMode((ICON_ID)ra->param.btn, ra->param.tPoint.x, ra->param.tPoint.y, ra->param.colorMode);
}

static void onButton_remapEmuIconRemove(uint32_t btn){
	RemapAction* ra = gui_menu->dataPtr;
	switch (btn) {
		case SCE_CTRL_CROSS:
			commitIconRule();
			gui_openMenuNext();
			break;
		case SCE_CTRL_CIRCLE:
			gui_openMenuPrev();
			break;
		case SCE_CTRL_LEFT:
		case SCE_CTRL_RIGHT:
			ra->param.btn = iconPickerStep((ICON_ID)ra->param.btn, btn == SCE_CTRL_RIGHT ? 1 : -1);
			break;
		default: onButton_generic(btn);
	}
}

static void onDraw_remapEmuIconRemove(uint menuY){
	int y = menuY;
	int ii = gui_calcStartingIndex(gui_menu->idx, gui_menu->num, gui_lines, BOTTOM_OFFSET);
	RemapAction* ra = gui_menu->dataPtr;
	for (int i = ii; i < min(ii + gui_lines, gui_menu->num); i++) {
		gui_setColor(i == gui_menu->idx, 1);
		rendererv_drawString(L_2, y += CHA_H, gui_menu->entries[i].name);
		gui_drawIconAtVFBMode((ICON_ID)ra->param.btn, UI_WIDTH - ICON_W - L_1, y, ra->param.colorMode);
	}
	if (gui_menu->num > 1)
		gui_drawFullScroll(ii > 0, ii + gui_lines < gui_menu->num, ((float)gui_menu->idx) / (gui_menu->num - 1));
}

void onDraw_remap(uint menuY){
    int y = menuY;
	int ii = gui_calcStartingIndex(gui_menu->idx, gui_menu->num, gui_lines, BOTTOM_OFFSET);
	for (int i = ii; i < min(ii + gui_lines, gui_menu->num); i++) {
		if (gui_menu->entries[i].dataUint == NEW_RULE_IDX){
			gui_setColor(i == gui_menu->idx, 1);
			rendererv_drawString(L_1, y += CHA_H, gui_menu->entries[i].name);
		} else if (gui_menu->entries[i].dataUint >= 0 && gui_menu->entries[i].dataUint < profile.remapsNum){
			struct RemapRule* rr = &profile.remaps[gui_menu->entries[i].dataUint];
			gui_setColorExt(i == gui_menu->idx, true, !rr->propagate || rr->disabled);
			char str[128] = "";
			if (rr->release && rr->trigger.type != REMAP_TYPE_GYROSCOPE)
				strcat(str, "[R] ");
			generateRemapTriggerName(str, rr);
			int len = cn_display_len(str) * CHA_W;
			rendererv_drawString(L_1, y += CHA_H, str);
			if (!rr->disabled){
				rendererv_setColor(theme[COLOR_DEFAULT]);
				rendererv_drawString(L_1 + len + CHA_W, y, ">");
			} else {
				rendererv_setColor(theme[COLOR_DANGER]);
				rendererv_drawString(L_1 + len + CHA_W, y, "X");
			}
			str[0] = '\0';
			generateRemapActionName(str, &rr->emu);
			{
				int maxCells = max(0, 30 - len / CHA_W);
				size_t n2 = strlen(str);
				size_t k = 0;
				int cells = 0;
				while (k < n2 && cells < maxCells){
					unsigned char cc = (unsigned char)str[k];
					size_t step = 1;
					if (cc >= 0xE0 && k + 2 < n2) step = 3;
					else if (cc >= 0xC0 && k + 1 < n2) step = 2;
					cells++;
					k += step;
				}
				str[k] = '\0';
			}
			gui_setColorExt(i == gui_menu->idx, true, rr->disabled);
			rendererv_drawString(L_1 + len + 3*CHA_W, y, str);
			switch (rr->turbo){
				case TURBO_DISABLED: break;
				case TURBO_SLOW: 	rendererv_drawString(UI_WIDTH - 4*CHA_W, y, "$K"); break;
				case TURBO_MEDIUM: 	rendererv_drawString(UI_WIDTH - 4*CHA_W, y, "$M"); break;
				case TURBO_FAST: 	rendererv_drawString(UI_WIDTH - 4*CHA_W, y, "$N"); break;
			}
			if (rr->sticky)
				rendererv_drawString(UI_WIDTH - 6*CHA_W, y, "$m");
		} else {
			gui_setColor(i == gui_menu->idx, 1);
			rendererv_drawString(L_1, y += CHA_H, gui_menu->entries[i].name);
		}
	}
	gui_drawFullScroll(ii > 0, ii + gui_lines < gui_menu->num, ((float)gui_menu->idx) / (gui_menu->num - 1));
}

#define MENU_REMAP_NUM 1
static struct MenuEntry menu_remap_entries_def[MENU_REMAP_NUM] = {
	(MenuEntry){.name = "<新建映射规则>", .desc = "$C 新建一条映射规则", .dataUint = NEW_RULE_IDX}};
static struct MenuEntry menu_remap_entries[REMAP_NUM + MENU_REMAP_NUM];
static struct Menu menu_remap = (Menu){
	.id = MENU_REMAP_ID, 
	.parent = MENU_MAIN_PROFILE_ID,
	.name = "$X 配置 > 映射规则", 
	.footer = 	"$C选择 $S禁用 $T传导 $;移除"
				"${粘滞 $}连发 $X返回 $:关闭",
	.onButton = onButton_remap,
	.onDraw = onDraw_remap,
	.onBuild = onBuild_remap,
	.num = 0,
	.entries = menu_remap_entries};

static struct Menu menu_remap_trigger_type = (Menu){
	.id = MENU_REMAP_TRIGGER_TYPE_ID, 
	.parent = MENU_REMAP_ID,
	.name = "选择触发", 
	.footer = 	"$C选择 $T额外 $S模式 $X返回 $:关闭",
	.onButton = onButton_remapTriggerType,
	.num = SIZE(menu_remap_trigger_type_press_entries),
	.entries = menu_remap_trigger_type_press_entries};

static struct MenuEntry menu_remap_trigger_front_touch_entries[] = {
	(MenuEntry){.name = "整个触摸板", .desc = "触发区域：整块触摸板",.icn = ICON_FULL, 	.dataUint = REMAP_TOUCH_ZONE_FULL},
	(MenuEntry){.name = "中央区域", .desc = "触发区域：中央", 		.icn = ICON_CENTER, .dataUint = REMAP_TOUCH_ZONE_CENTER},
	(MenuEntry){.name = "左区域", .desc = "触发区域：左侧", 		.icn = ICON_L, 		.dataUint = REMAP_TOUCH_ZONE_L},
	(MenuEntry){.name = "右区域", .desc = "触发区域：右侧", 		.icn = ICON_R, 		.dataUint = REMAP_TOUCH_ZONE_R},
	(MenuEntry){.name = "左上区域", .desc = "触发区域：左上", 	.icn = ICON_TL, 	.dataUint = REMAP_TOUCH_ZONE_TL},
	(MenuEntry){.name = "右上区域", .desc = "触发区域：右上", 	.icn = ICON_TR, 	.dataUint = REMAP_TOUCH_ZONE_TR},
	(MenuEntry){.name = "左下区域", .desc = "触发区域：左下", .icn = ICON_BL, 	.dataUint = REMAP_TOUCH_ZONE_BL},
	(MenuEntry){.name = "右下区域", .desc = "触发区域：右下",.icn = ICON_BR, 	.dataUint = REMAP_TOUCH_ZONE_BR},
	(MenuEntry){.name = "自定义区域", .desc = "触发区域：自定义位置", 		.icn = ICON_FT, 	.dataUint = REMAP_TOUCH_CUSTOM}};
static struct Menu menu_remap_trigger_front_touch = (Menu){
	.id = MENU_REMAP_TRIGGER_TOUCH_FRONT_ID, 
	.parent = MENU_REMAP_TRIGGER_TYPE_ID,
	.name = "$F 选择触摸点", 
	.footer = 	"$C选择 $X返回 $:关闭",
	.onButton = onButton_remapTriggerTouch,
	.num = SIZE(menu_remap_trigger_front_touch_entries),
	.entries = menu_remap_trigger_front_touch_entries};

static struct MenuEntry menu_remap_trigger_back_touch_entries[] = {
	(MenuEntry){.name = "整个触摸板", .desc = "触发区域：整块触摸板",	.icn = ICON_FULL, 	.dataUint = REMAP_TOUCH_ZONE_FULL},
	(MenuEntry){.name = "中央区域", .desc = "触发区域：中央", 		.icn = ICON_CENTER, .dataUint = REMAP_TOUCH_ZONE_CENTER},
	(MenuEntry){.name = "左区域", .desc = "触发区域：左侧", 		.icn = ICON_L, 		.dataUint = REMAP_TOUCH_ZONE_L},
	(MenuEntry){.name = "右区域", .desc = "触发区域：右侧", 		.icn = ICON_R, 		.dataUint = REMAP_TOUCH_ZONE_R},
	(MenuEntry){.name = "左上区域", .desc = "触发区域：左上", 	.icn = ICON_TL, 	.dataUint = REMAP_TOUCH_ZONE_TL},
	(MenuEntry){.name = "右上区域", .desc = "触发区域：右上", 	.icn = ICON_TR, 	.dataUint = REMAP_TOUCH_ZONE_TR},
	(MenuEntry){.name = "左下区域", .desc = "触发区域：左下", .icn = ICON_BL, 	.dataUint = REMAP_TOUCH_ZONE_BL},
	(MenuEntry){.name = "右下区域", .desc = "触发区域：右下",.icn = ICON_BR, 	.dataUint = REMAP_TOUCH_ZONE_BR},
	(MenuEntry){.name = "自定义区域", .desc = "用坐标自定义触摸区域", 		.icn = ICON_BT, 	.dataUint = REMAP_TOUCH_CUSTOM}};
static struct Menu menu_remap_trigger_back_touch = (Menu){
	.id = MENU_REMAP_TRIGGER_TOUCH_BACK_ID, 
	.parent = MENU_REMAP_TRIGGER_TYPE_ID,
	.name = "$B 选择触摸点", 
	.footer = 	"$C选择 $X返回 $:关闭",
	.onButton = onButton_remapTriggerTouch,
	.num = SIZE(menu_remap_trigger_back_touch_entries),
	.entries = menu_remap_trigger_back_touch_entries};

static struct MenuEntry menu_remap_trigger_gyro_entries[] = {
	(MenuEntry){.name = "$Z 帧率/镜头模式:", 			.type = HEADER_TYPE},
	(MenuEntry){.name = "左移", .desc = "陀螺仪方向：该动作", 	.icn = ICON_GY_LEFT, 		.dataUint = REMAP_GYRO_LEFT},
	(MenuEntry){.name = "右移", .desc = "陀螺仪方向：该动作", 	.icn = ICON_GY_RIGHT, 		.dataUint = REMAP_GYRO_RIGHT},
	(MenuEntry){.name = "上移", .desc = "陀螺仪方向：该动作", 		.icn = ICON_GY_UP, 			.dataUint = REMAP_GYRO_UP},
	(MenuEntry){.name = "下移", .desc = "陀螺仪方向：该动作", 	.icn = ICON_GY_DOWN, 		.dataUint = REMAP_GYRO_DOWN},
	(MenuEntry){.name = "左倾", .desc = "陀螺仪方向：该动作", 	.icn = ICON_GY_ROLLLEFT, 	.dataUint = REMAP_GYRO_ROLL_LEFT},
	(MenuEntry){.name = "右倾", .desc = "陀螺仪方向：该动作", 	.icn = ICON_GY_ROLLRIGHT, 	.dataUint = REMAP_GYRO_ROLL_RIGHT},
	(MenuEntry){.name = "$Y 飞行/竞速模式:", 			.type = HEADER_TYPE},
	(MenuEntry){.name = "左移", .desc = "陀螺仪方向：该动作", 	.icn = ICON_GY_LEFT, 		.dataUint = REMAP_GYRO_SIM_LEFT},
	(MenuEntry){.name = "右移", .desc = "陀螺仪方向：该动作", 	.icn = ICON_GY_RIGHT, 		.dataUint = REMAP_GYRO_SIM_RIGHT},
	(MenuEntry){.name = "上移", .desc = "陀螺仪方向：该动作", 		.icn = ICON_GY_UP, 			.dataUint = REMAP_GYRO_SIM_UP},
	(MenuEntry){.name = "下移", .desc = "陀螺仪方向：该动作", 	.icn = ICON_GY_DOWN, 		.dataUint = REMAP_GYRO_SIM_DOWN},
	(MenuEntry){.name = "左倾", .desc = "陀螺仪方向：该动作", 	.icn = ICON_GY_ROLLLEFT, 	.dataUint = REMAP_GYRO_SIM_ROLL_LEFT},
	(MenuEntry){.name = "右倾", .desc = "陀螺仪方向：该动作", 	.icn = ICON_GY_ROLLRIGHT, 	.dataUint = REMAP_GYRO_SIM_ROLL_RIGHT}};
static struct Menu menu_remap_trigger_gyro = (Menu){
	.id = MENU_REMAP_TRIGGER_GYRO_ID, 
	.parent = MENU_REMAP_TRIGGER_TYPE_ID,
	.name = "$E 选择陀螺仪动作", 
	.footer = 	"$C选择 $X返回 $:关闭",
	.onButton = onButton_remapTriggerGyro,
	.num = SIZE(menu_remap_trigger_gyro_entries),
	.entries = menu_remap_trigger_gyro_entries};

static struct MenuEntry menu_remap_emu_type_entries[] = {
	(MenuEntry){.name = "按键", .desc = "模拟成按键输入", 						.icn = ICON_BTN_CROSS, 	.dataUint = REMAP_TYPE_BUTTON},
	(MenuEntry){.name = "左摇杆", .desc = "模拟成左摇杆输入", 			.icn = ICON_LS_UP, 		.dataUint = REMAP_TYPE_LEFT_ANALOG},
	(MenuEntry){.name = "左摇杆 [数字]", .desc = "模拟成数字左摇杆", 	.icn = ICON_LS_UP,		.dataUint = REMAP_TYPE_LEFT_ANALOG_DIGITAL},
	(MenuEntry){.name = "右摇杆", .desc = "模拟成右摇杆输入", 			.icn = ICON_RS_UP,		.dataUint = REMAP_TYPE_RIGHT_ANALOG},
	(MenuEntry){.name = "右摇杆 [数字]", .desc = "模拟成数字右摇杆", .icn = ICON_RS_UP,		.dataUint = REMAP_TYPE_RIGHT_ANALOG_DIGITAL},
	(MenuEntry){.name = "正面触摸", .desc = "模拟成正面触摸", 					.icn = ICON_FT,			.dataUint = REMAP_TYPE_FRONT_TOUCH_POINT},
	(MenuEntry){.name = "背面触摸", .desc = "模拟成背面触摸", 					.icn = ICON_BT, 		.dataUint = REMAP_TYPE_BACK_TOUCH_POINT},
	(MenuEntry){.name = "系统操作", .desc = "触发时执行系统操作", 				.icn = ICON_DANGER,		.dataUint = REMAP_TYPE_SYSACTIONS},
	(MenuEntry){.name = "图标", .desc = "触发时显示图标", 					.icn = ICON_NEUTRAL, 	.dataUint = REMAP_TYPE_ICON_ACTIONS},
	(MenuEntry){.name = "reVita 设置", .desc = "切换本插件的设置", 				.icn = ICON_CONFIG,		.dataUint = REMAP_TYPE_REMAPSV_ACTIONS},
	(MenuEntry){.name = "已禁用", .desc = "该映射已关闭", 					.icn = ICON_DISABLED, 	.dataUint = REMAP_TYPE_DISABLED}};
static struct Menu menu_remap_emu_type = (Menu){
	.id = MENU_REMAP_EMU_TYPE_ID, 
	.parent = MENU_REMAP_ID,
	.name = "选择模拟", 
	.footer = 	"$C选择 $X返回 $:关闭",
	.onButton = onButton_remapEmuType,
	.num = SIZE(menu_remap_emu_type_entries), 
	.entries = menu_remap_emu_type_entries};

static struct MenuEntry menu_remap_emu_touch_front_entries[] = {
	(MenuEntry){.name = "中央触摸", .desc = "模拟中央位置触摸", 			.icn = ICON_CENTER, .dataUint = REMAP_TOUCH_ZONE_CENTER},
	(MenuEntry){.name = "左侧触摸", .desc = "模拟左侧触摸", 				.icn = ICON_L, 		.dataUint = REMAP_TOUCH_ZONE_L},
	(MenuEntry){.name = "右侧触摸", .desc = "模拟右侧触摸", 				.icn = ICON_R, 		.dataUint = REMAP_TOUCH_ZONE_R},
	(MenuEntry){.name = "左上触摸", .desc = "模拟左上触摸", 			.icn = ICON_TL, 	.dataUint = REMAP_TOUCH_ZONE_TL},
	(MenuEntry){.name = "右上触摸", .desc = "模拟右上触摸", 			.icn = ICON_TR, 	.dataUint = REMAP_TOUCH_ZONE_TR},
	(MenuEntry){.name = "左下触摸", .desc = "模拟左下触摸", 		.icn = ICON_BL, 	.dataUint = REMAP_TOUCH_ZONE_BL},
	(MenuEntry){.name = "右下触摸", .desc = "模拟右下触摸", 		.icn = ICON_BR, 	.dataUint = REMAP_TOUCH_ZONE_BR},
	(MenuEntry){.name = "自定义触摸", .desc = "模拟自定义位置触摸", 			.icn = ICON_TOUCH, 	.dataUint = REMAP_TOUCH_CUSTOM},
	(MenuEntry){.name = "滑动", .desc = "模拟一次滑动", 					.icn = ICON_SWIPE, 	.dataUint = REMAP_TOUCH_SWIPE},
	(MenuEntry){.name = "$U 控制的滑动", .desc = "由该按键控制滑动", .icn = ICON_SWIPE, 	.dataUint = REMAP_TOUCH_SWIPE_SMART_L},
	(MenuEntry){.name = "$u 控制的滑动", .desc = "由该摇杆控制滑动", .icn = ICON_SWIPE, 	.dataUint = REMAP_TOUCH_SWIPE_SMART_R},
	(MenuEntry){.name = "$x 控制的滑动", .desc = "由该按键控制滑动", .icn = ICON_SWIPE, 	.dataUint = REMAP_TOUCH_SWIPE_SMART_DPAD}};
static struct Menu menu_remap_emu_touch_front = (Menu){
	.id = MENU_REMAP_EMU_TOUCH_FRONT_ID, 
	.parent = MENU_REMAP_EMU_TYPE_ID,
	.name = "$F 选择触摸点", 
	.footer = 	"$C选择 $X返回 $:关闭",
	.onButton = onButton_remapEmuTouch,
	.num = SIZE(menu_remap_emu_touch_front_entries),
	.entries = menu_remap_emu_touch_front_entries};

static struct MenuEntry menu_remap_emu_touch_back_entries[] = {
	(MenuEntry){.name = "中央触摸", .desc = "模拟中央位置触摸", 			.icn = ICON_CENTER, .dataUint = REMAP_TOUCH_ZONE_CENTER},
	(MenuEntry){.name = "左侧触摸", .desc = "模拟左侧触摸", 				.icn = ICON_L, 		.dataUint = REMAP_TOUCH_ZONE_L},
	(MenuEntry){.name = "右侧触摸", .desc = "模拟右侧触摸", 				.icn = ICON_R, 		.dataUint = REMAP_TOUCH_ZONE_R},
	(MenuEntry){.name = "左上触摸", .desc = "模拟左上触摸", 			.icn = ICON_TL, 	.dataUint = REMAP_TOUCH_ZONE_TL},
	(MenuEntry){.name = "右上触摸", .desc = "模拟右上触摸", 			.icn = ICON_TR, 	.dataUint = REMAP_TOUCH_ZONE_TR},
	(MenuEntry){.name = "左下触摸", .desc = "模拟左下触摸", 		.icn = ICON_BL, 	.dataUint = REMAP_TOUCH_ZONE_BL},
	(MenuEntry){.name = "右下触摸", .desc = "模拟右下触摸", 		.icn = ICON_BR, 	.dataUint = REMAP_TOUCH_ZONE_BR},
	(MenuEntry){.name = "自定义触摸", .desc = "模拟自定义位置触摸", 			.icn = ICON_TOUCH, 	.dataUint = REMAP_TOUCH_CUSTOM},
	(MenuEntry){.name = "滑动", .desc = "模拟一次滑动", 					.icn = ICON_SWIPE, 	.dataUint = REMAP_TOUCH_SWIPE},
	(MenuEntry){.name = "$U 控制的滑动", .desc = "由该按键控制滑动", .icn = ICON_SWIPE, 	.dataUint = REMAP_TOUCH_SWIPE_SMART_L},
	(MenuEntry){.name = "$u 控制的滑动", .desc = "由该摇杆控制滑动", .icn = ICON_SWIPE, 	.dataUint = REMAP_TOUCH_SWIPE_SMART_R},
	(MenuEntry){.name = "$x 控制的滑动", .desc = "由该按键控制滑动", .icn = ICON_SWIPE, 	.dataUint = REMAP_TOUCH_SWIPE_SMART_DPAD}};
static struct Menu menu_remap_emu_touch_back = (Menu){
	.id = MENU_REMAP_EMU_TOUCH_BACK_ID, 
	.parent = MENU_REMAP_EMU_TYPE_ID,
	.name = "$B 选择触摸点", 
	.footer = 	"$C选择 $X返回 $:关闭",
	.onButton = onButton_remapEmuTouch,
	.num = SIZE(menu_remap_emu_touch_back_entries),
	.entries = menu_remap_emu_touch_back_entries};

static struct MenuEntry menu_remap_emu_sysactions_entries[] = {
	(MenuEntry){.name = "软重启", .desc = "触发时执行该系统操作", 					.dataUint = REMAP_SYS_RESET_SOFT},
	(MenuEntry){.name = "重启", .desc = "触发时执行该系统操作", 						.dataUint = REMAP_SYS_RESET_COLD},
	(MenuEntry){.name = "关机", .desc = "触发时执行该系统操作", 					.dataUint = REMAP_SYS_STANDBY},
	(MenuEntry){.name = "待机", .desc = "触发时执行该系统操作", 						.dataUint = REMAP_SYS_SUSPEND},
	(MenuEntry){.name = "关闭屏幕", .desc = "触发时执行该系统操作",					.dataUint = REMAP_SYS_DISPLAY_OFF},
	(MenuEntry){.name = "结束应用", .desc = "触发时执行该系统操作", 					.dataUint = REMAP_SYS_KILL},
	(MenuEntry){.name = "亮度 +", .desc = "触发时执行该系统操作", 				.dataUint = REMAP_SYS_BRIGHTNESS_INC},
	(MenuEntry){.name = "亮度 -", .desc = "触发时执行该系统操作", 				.dataUint = REMAP_SYS_BRIGHTNESS_DEC},
	(MenuEntry){.name = "切换副配置", .desc = "切换到另一套配置", 	.dataUint = REMAP_SYS_TOGGLE_SECONDARY},
	(MenuEntry){.name = "存档备份", .desc = "触发时执行该系统操作", 				.dataUint = REMAP_SYS_SAVE_BACKUP},
	(MenuEntry){.name = "存档还原", .desc = "触发时执行该系统操作", 			.dataUint = REMAP_SYS_SAVE_RESTORE},
	(MenuEntry){.name = "存档删除备份", .desc = "触发时执行该系统操作", 		.dataUint = REMAP_SYS_SAVE_DELETE},
	(MenuEntry){.name = "校准体感", .desc = "触发时执行该系统操作", 			.dataUint = REMAP_SYS_CALIBRATE_MOTION}};
static struct Menu menu_remap_emu_sysactions = (Menu){
	.id = MENU_REMAP_EMU_SYSACTIONS_ID, 
	.name = "$! 系统操作",
	.footer = 	"$C选择 $X返回 $:关闭",
	.onButton = onButton_remapEmuActions,
	.num = SIZE(menu_remap_emu_sysactions_entries),
	.entries = menu_remap_emu_sysactions_entries};

static struct MenuEntry menu_remap_emu_icon_actions_entries[] = {
	(MenuEntry){.name = "绘制图标", .desc = "在屏幕上绘制图标", 		.icn = ICON_ADD, 		.dataUint = REMAP_ICON_DRAW},
	(MenuEntry){.name = "移除图标", .desc = "移除该图标", 		.icn = ICON_REMOVE, 	.dataUint = REMAP_ICON_REMOVE},
	(MenuEntry){.name = "移除全部图标", .desc = "移除所有图标", 	.icn = ICON_DISABLED, 	.dataUint = REMAP_ICON_REMOVE_ALL}};
static struct Menu menu_remap_emu_icon_actions = (Menu){
	.id = MENU_REMAP_EMU_ICON_ACTIONS_ID,
	.parent = MENU_REMAP_EMU_TYPE_ID,
	.name = "图标操作",
	.footer = 	"$C选择 $X返回 $:关闭",
	.onButton = onButton_remapEmuIconActions,
	.num = SIZE(menu_remap_emu_icon_actions_entries),
	.entries = menu_remap_emu_icon_actions_entries};

static struct MenuEntry menu_remap_emu_icon_draw_entries[] = {
	(MenuEntry){.name = "图标", .desc = "选择图标图案", 		.dataUint = ICON_PICKER_ICON},
	(MenuEntry){.name = "色彩模式", .desc = "选择图标色彩", 	.dataUint = ICON_PICKER_COLOR_MODE},
	(MenuEntry){.name = "位置 X", .desc = "调整图标横向位置", 		.dataUint = ICON_PICKER_X},
	(MenuEntry){.name = "位置 Y", .desc = "调整图标纵向位置", 		.dataUint = ICON_PICKER_Y}};
static struct Menu menu_remap_emu_icon_draw = (Menu){
	.id = MENU_REMAP_EMU_ICON_DRAW_ID,
	.parent = MENU_REMAP_EMU_ICON_ACTIONS_ID,
	.name = "绘制图标",
	.footer = 	"$U$u移动 $<$>切换 ${$}加快 $X返回 $:关闭",
	.onInput = onInput_remapEmuIconDraw,
	.onButton = onButton_remapEmuIconDraw,
	.onDraw = onDraw_remapEmuIconDraw,
	.onDrawFB = onDrawFB_remapEmuIconDraw,
	.num = SIZE(menu_remap_emu_icon_draw_entries),
	.entries = menu_remap_emu_icon_draw_entries};

static struct MenuEntry menu_remap_emu_icon_remove_entries[] = {
	(MenuEntry){.name = "图标", .desc = "选择要绘制的图标图案", 		.dataUint = ICON_PICKER_ICON}};
static struct Menu menu_remap_emu_icon_remove = (Menu){
	.id = MENU_REMAP_EMU_ICON_REMOVE_ID,
	.parent = MENU_REMAP_EMU_ICON_ACTIONS_ID,
	.name = "移除图标",
	.footer = 	"$<$>切换 $X返回 $:关闭",
	.onButton = onButton_remapEmuIconRemove,
	.onDraw = onDraw_remapEmuIconRemove,
	.num = SIZE(menu_remap_emu_icon_remove_entries),
	.entries = menu_remap_emu_icon_remove_entries};

static struct MenuEntry menu_remap_emu_remapsv_entries[] = {
	// (MenuEntry){.name = "摇杆宽域模式", .desc = "扩大摇杆模拟范围", 	.icn = ICON_LS_UP,			.dataUint = PR_AN_MODE_WIDE},
	(MenuEntry){.name = "绘制触摸", .desc = "显示模拟的触摸点", 			.icn = ICON_TOUCH,			.dataUint = PR_TO_DRAW_POINT},
	(MenuEntry){.name = "绘制滑动", .desc = "显示模拟的滑动", 			.icn = ICON_SWIPE,			.dataUint = PR_TO_DRAW_SWIPE},
	(MenuEntry){.name = "绘制智能滑动", .desc = "按方向显示智能滑动", 	.icn = ICON_SWIPE,			.dataUint = PR_TO_DRAW_SMART_SWIPE},
	(MenuEntry){.name = "原生绘制触摸", .desc = "用原生方式绘制触摸", 	.icn = ICON_TOUCH,			.dataUint = PR_TO_DRAW_NATIVE},
	(MenuEntry){.name = "互换触摸板", .desc = "交换前后触摸板", 		.icn = ICON_BT,				.dataUint = PR_TO_SWAP},
	(MenuEntry){.name = "互换 $[$]<>${$}", .desc = "交换方向键与左摇杆", 		.icn = ICON_BTN_DS4TOUCH,	.dataUint = PR_CO_SWAP_BUTTONS},
	(MenuEntry){.name = "虚拟 PS4 手柄", .desc = "模拟一个 PS4 手柄", 			.icn = ICON_BTN_DS4TOUCH,	.dataUint = PR_CO_EMULATE_DS4},
	(MenuEntry){.name = "PS4 体感", .desc = "为虚拟手柄提供体感", 			.icn = ICON_GY_ROLLLEFT,	.dataUint = PR_GY_DS4_MOTION},
	(MenuEntry){.name = "死区带宽", .desc = "设置摇杆死区带宽", 			.icn = ICON_GY_ROLLRIGHT,	.dataUint = PR_GY_DEADBAND}};
static struct Menu menu_remap_emu_remapsv = (Menu){
	.id = MENU_REMAP_EMU_REMAPSV_ID, 
	.name = "$! 兼容配置选项",
	.footer = 	"$C选择 $X返回 $:关闭",
	.onButton = onButton_remapEmuActions,
	.num = SIZE(menu_remap_emu_remapsv_entries),
	.entries = menu_remap_emu_remapsv_entries};

void onBuild_remap(Menu* m){
	ui_ruleEdited = remap_createRemapRule();
	ui_ruleEditedTriggerIdx = 0;
	ui_ruleEditedSetExtraTriggerAfterThis = false;
	m->num = profile.remapsNum + MENU_REMAP_NUM;
	int idx = 0;
	for (int i = 0; i < profile.remapsNum; i++){
		menu_remap_entries[idx].dataUint = i;
		menu_remap_entries[idx].name = "";
		menu_remap_entries[idx].desc = "选中后可用 $S 禁用、$; 移除该规则";
		menu_remap_entries[idx].descBuf = NULL;
		idx++;
	}
	for (int i = 0; i < MENU_REMAP_NUM; i++){
		menu_remap_entries[idx].dataUint = menu_remap_entries_def[i].dataUint;
		menu_remap_entries[idx].name = menu_remap_entries_def[i].name;
		menu_remap_entries[idx].desc = menu_remap_entries_def[i].desc;
		menu_remap_entries[idx].descBuf = NULL;
		idx++;
	}
}
void menu_initRemap(){
	gui_registerMenu(&menu_remap);
	gui_registerMenu(&menu_remap_trigger_type);
	gui_registerMenu(&menu_remap_trigger_front_touch);
	gui_registerMenu(&menu_remap_trigger_back_touch);
	gui_registerMenu(&menu_remap_trigger_gyro);
	gui_registerMenu(&menu_remap_emu_type);
	gui_registerMenu(&menu_remap_emu_touch_front);
	gui_registerMenu(&menu_remap_emu_touch_back);
	gui_registerMenu(&menu_remap_emu_sysactions);
	gui_registerMenu(&menu_remap_emu_icon_actions);
	gui_registerMenu(&menu_remap_emu_icon_draw);
	gui_registerMenu(&menu_remap_emu_icon_remove);
	gui_registerMenu(&menu_remap_emu_remapsv);
}
