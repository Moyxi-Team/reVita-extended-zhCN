#include <vitasdkkern.h>
#include "../../main.h"
#include "../../common.h"
#include "../../fio/settings.h"
#include "../gui.h"
#include "../renderer.h"
#include "../rendererv.h"
#include "menu.h"

void onButton_analog(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_SELECT: profile_resetAnalog(); break;
		default: onButton_genericEntries(btn);
	}
}

static struct MenuEntry menu_analog_entries[] = {
	// (MenuEntry){.name = "通用", .type = HEADER_TYPE},
	// (MenuEntry){.name = "摇杆宽域模式", .icn = ICON_LS_UP,  .dataPE = &profile.entries[PR_AN_MODE_WIDE]},
	(MenuEntry){.name = "摇杆死区", .type = HEADER_TYPE},
	(MenuEntry){.name = "左摇杆", .desc = "左摇杆整体死区，越大越不易漂移", .icn = ICON_LS_UP,  .dataPE = &profile.entries[PR_AN_LEFT_DEADZONE]},
	(MenuEntry){.name = "左摇杆 - X 轴", .desc = "左摇杆横向死区", .icn = ICON_LS_LEFT,  .dataPE = &profile.entries[PR_AN_LEFT_DEADZONE_X]},
	(MenuEntry){.name = "左摇杆 - Y 轴", .desc = "左摇杆纵向死区", .icn = ICON_LS_UP,.dataPE = &profile.entries[PR_AN_LEFT_DEADZONE_Y]},
	(MenuEntry){.name = "右摇杆", .desc = "右摇杆整体死区，越大越不易漂移", .icn = ICON_RS_UP,  .dataPE = &profile.entries[PR_AN_RIGHT_DEADZONE]},
	(MenuEntry){.name = "右摇杆 - X 轴", .desc = "右摇杆横向死区", .icn = ICON_RS_LEFT,  .dataPE = &profile.entries[PR_AN_RIGHT_DEADZONE_X]},
	(MenuEntry){.name = "右摇杆 - Y 轴", .desc = "右摇杆纵向死区", .icn = ICON_RS_UP,.dataPE = &profile.entries[PR_AN_RIGHT_DEADZONE_Y]}};
static struct Menu menu_analog = (Menu){
	.id = MENU_ANALOG_ID, 
	.parent = MENU_MAIN_PROFILE_ID,
	.name = "$u 配置 > 摇杆", 
	.footer = 	"$<$>${$}切换 $S重置 $;全部重置     "
				"$X返回                          $:关闭",
	.onButton = onButton_analog,
	.num = SIZE(menu_analog_entries), 
	.entries = menu_analog_entries};

void menu_initAnalog(){
	gui_registerMenu(&menu_analog);
}