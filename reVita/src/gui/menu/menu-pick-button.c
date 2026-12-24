#include <vitasdkkern.h>
#include "../../vitasdkext.h"
#include "../../common.h"
#include "../../fio/settings.h"
#include "../gui.h"
#include "../renderer.h"
#include "../rendererv.h"
#include "menu.h"

void onButton_pickButton(uint32_t btn){
	uint32_t* btnP = gui_menu->dataPtr;
	switch (btn) {
		case SCE_CTRL_SQUARE:
			btn_toggle(btnP, gui_getEntry()->dataUint);
			break;
		case SCE_CTRL_CROSS:
			if (!*btnP) break;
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
		case SCE_CTRL_TRIANGLE: 
			*btnP = 0;
			break;
		default: onButton_generic(btn);
	}
}

void onDrawEntry_pickButton(int x, int y, MenuEntry* me, bool isSelected, bool hasHeaders){
    gui_setColor(isSelected, !btn_has(*(uint32_t*)gui_menu->dataPtr, me->dataUint));
	rendererv_drawCharIcon(me->icn, L_1 + hasHeaders * CHA_W, y);
	rendererv_drawString(L_1 + 3*CHA_W + hasHeaders * CHA_W, y, me->name);
}

void onDrawHeader_pickButton(){
	char str[64] = "\0";
	gui_generateBtnComboName(str, *(uint32_t*)gui_menu->dataPtr, 12);
	rendererv_drawStringF(L_0, 3, "%s: %s", gui_menu->name, str);
}

static struct MenuEntry menu_pick_button_entries[] = {
	(MenuEntry){.name = "叉键", .desc = "选中该键作为输入", 	.icn = ICON_BTN_CROSS, 		.dataUint = SCE_CTRL_CROSS},
	(MenuEntry){.name = "圆圈键", .desc = "选中该键作为输入", 	.icn = ICON_BTN_CIRCLE, 	.dataUint = SCE_CTRL_CIRCLE},
	(MenuEntry){.name = "三角键", .desc = "选中该键作为输入", .icn = ICON_BTN_TRIANGLE, 	.dataUint = SCE_CTRL_TRIANGLE},
	(MenuEntry){.name = "方块键", .desc = "选中该键作为输入", 	.icn = ICON_BTN_SQUARE, 	.dataUint = SCE_CTRL_SQUARE},
	(MenuEntry){.name = "左", .desc = "选中该键作为输入", 	.icn = ICON_BTN_LEFT, 		.dataUint = SCE_CTRL_LEFT},
	(MenuEntry){.name = "右", .desc = "选中该键作为输入", 	.icn = ICON_BTN_RIGHT, 		.dataUint = SCE_CTRL_RIGHT},
	(MenuEntry){.name = "上", .desc = "选中该键作为输入", 		.icn = ICON_BTN_UP, 		.dataUint = SCE_CTRL_UP},
	(MenuEntry){.name = "下", .desc = "选中该键作为输入", 	.icn = ICON_BTN_DONW, 		.dataUint = SCE_CTRL_DOWN},
	(MenuEntry){.name = "开始键", .desc = "选中该键作为输入", 	.icn = ICON_BTN_START, 		.dataUint = SCE_CTRL_START},
	(MenuEntry){.name = "选择", .desc = "选中该键作为输入", 	.icn = ICON_BTN_SELECT, 	.dataUint = SCE_CTRL_SELECT},
	(MenuEntry){.name = "L1", .desc = "选中该键作为输入", 		.icn = ICON_BTN_L1, 		.dataUint = SCE_CTRL_L1},
	(MenuEntry){.name = "R1", .desc = "选中该键作为输入", 		.icn = ICON_BTN_R1, 		.dataUint = SCE_CTRL_R1},
	(MenuEntry){.name = "L2", .desc = "选中该键作为输入", 		.icn = ICON_BTN_L2, 		.dataUint = SCE_CTRL_L2},
	(MenuEntry){.name = "R2", .desc = "选中该键作为输入", 		.icn = ICON_BTN_R2, 		.dataUint = SCE_CTRL_R2},
	(MenuEntry){.name = "L3", .desc = "选中该键作为输入", 		.icn = ICON_BTN_L3, 		.dataUint = SCE_CTRL_L3},
	(MenuEntry){.name = "R3", .desc = "选中该键作为输入", 		.icn = ICON_BTN_R3, 		.dataUint = SCE_CTRL_R3},
	(MenuEntry){.name = "音量 +", .desc = "选中该键作为输入", 	.icn = ICON_BTN_VOLUP, 		.dataUint = SCE_CTRL_VOLUP},
	(MenuEntry){.name = "音量 -", .desc = "选中该键作为输入", .icn = ICON_BTN_VOLDOWN, 	.dataUint = SCE_CTRL_VOLDOWN},
	(MenuEntry){.name = "电源", .desc = "选中该键作为输入", 	.icn = ICON_BTN_POWER, 		.dataUint = SCE_CTRL_POWER},
	(MenuEntry){.name = "PS", .desc = "选中该键作为输入", 		.icn = ICON_BTN_PS, 		.dataUint = SCE_CTRL_PSBUTTON},
	(MenuEntry){.name = "PS4 触摸板", .desc = "选中该键作为输入",.icn = ICON_BTN_DS4TOUCH, 	.dataUint = SCE_CTRL_TOUCHPAD},
	(MenuEntry){.name = "PS5 麦克风", .desc = "选中该键作为输入",	.icn = ICON_MIC, 			.dataUint = SCE_CTRL_MIC},
	(MenuEntry){.name = "耳机", .desc = "选中该键作为输入",.icn = ICON_HEADPHONES, 	.dataUint = SCE_CTRL_HEADPHONE}};
static struct Menu menu_pick_button = (Menu){
	.id = MENU_PICK_BUTTON_ID, 
	.parent = MENU_REMAP_TRIGGER_TYPE_ID,
	.name = "按键", 
	.footer = 	"$S选择 $C继续 $T全部清除 "
				"$X返回 $:关闭",
	.onButton = onButton_pickButton,
	.onDrawHeader = onDrawHeader_pickButton,
	.num = SIZE(menu_pick_button_entries), 
	.entries = menu_pick_button_entries};

void menu_initPickButton(){
	for (int i = 0; i < menu_pick_button.num; i++)
		menu_pick_button.entries[i].onDraw = onDrawEntry_pickButton;

	gui_registerMenu(&menu_pick_button);
}
