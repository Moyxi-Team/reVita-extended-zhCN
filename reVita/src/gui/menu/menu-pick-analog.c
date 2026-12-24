#include <vitasdkkern.h>
#include "../../main.h"
#include "../../common.h"
#include "../../fio/settings.h"
#include "../gui.h"
#include "menu.h"

void onButton_pickAnalog(uint32_t btn){
	enum REMAP_ACTION* actn = gui_menu->dataPtr;
	switch (btn) {
		case SCE_CTRL_CROSS:
			*actn = gui_getEntry()->dataUint;
			if (gui_menu->next == MENU_REMAP_TRIGGER_TYPE_ID)
				remap_menu_advanceTriggerClause();
			else if (gui_menu->next == MENU_REMAP_ID){
				if (ui_ruleEditedIdx >= 0) 
					profile.remaps[ui_ruleEditedIdx] = ui_ruleEdited;
				else
					profile_addRemapRule(ui_ruleEdited);
			}
			gui_openMenuNext();
			break;
		case SCE_CTRL_CIRCLE: gui_openMenuPrev(); break;
		default: onButton_generic(btn);
	}
}

static struct MenuEntry menu_pick_analog_left_entries[] = {
	(MenuEntry){.name = "左移", .desc = "选中该摇杆方向",	.icn = ICON_LS_LEFT, 	.dataUint = REMAP_ANALOG_LEFT},
	(MenuEntry){.name = "右移", .desc = "选中该摇杆方向",	.icn = ICON_LS_RIGHT,	.dataUint = REMAP_ANALOG_RIGHT},
	(MenuEntry){.name = "上移", .desc = "选中该摇杆方向", 		.icn = ICON_LS_UP,	 	.dataUint = REMAP_ANALOG_UP},
	(MenuEntry){.name = "下移", .desc = "选中该摇杆方向", 	.icn = ICON_LS_DOWN,	.dataUint = REMAP_ANALOG_DOWN}};
static struct Menu menu_pick_analog_left = (Menu){
	.id = MENU_PICK_ANALOG_LEFT_ID, 
	.parent = MENU_REMAP_TRIGGER_TYPE_ID,
	.name = "$L 选择摇杆方向", 
	.footer = 	"$C选择 $X返回 $:关闭",
	.onButton = onButton_pickAnalog,
	.num = SIZE(menu_pick_analog_left_entries), 
	.entries = menu_pick_analog_left_entries};
	
static struct MenuEntry menu_pick_analog_right_entries[] = {
	(MenuEntry){.name = "左移", .desc = "选中该摇杆方向", 	.icn = ICON_RS_LEFT, 	.dataUint = REMAP_ANALOG_LEFT},
	(MenuEntry){.name = "右移", .desc = "选中该摇杆方向",	.icn = ICON_RS_RIGHT, 	.dataUint = REMAP_ANALOG_RIGHT},
	(MenuEntry){.name = "上移", .desc = "选中该摇杆方向", 		.icn = ICON_RS_UP, 		.dataUint = REMAP_ANALOG_UP},
	(MenuEntry){.name = "下移", .desc = "选中该摇杆方向", 	.icn = ICON_RS_DOWN, 	.dataUint = REMAP_ANALOG_DOWN}};
static struct Menu menu_pick_analog_right = (Menu){
	.id = MENU_PICK_ANALOG_RIGHT_ID, 
	.parent = MENU_REMAP_TRIGGER_TYPE_ID,
	.name = "$l 选择摇杆方向", 
	.footer = 	"$C选择 $X返回 $:关闭",
	.onButton = onButton_pickAnalog,
	.num = SIZE(menu_pick_analog_right_entries), 
	.entries = menu_pick_analog_right_entries};

void menu_initPickAnalog(){
	gui_registerMenu(&menu_pick_analog_left);
	gui_registerMenu(&menu_pick_analog_right);
}
