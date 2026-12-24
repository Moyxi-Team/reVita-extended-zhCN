#include <vitasdkkern.h>
#include "../../log.h"
#include "../../main.h"
#include "../../common.h"
#include "../../fio/settings.h"
#include "../gui.h"
#include "../renderer.h"
#include "../rendererv.h"
#include "menu.h"

void onButton_touch(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_SELECT: profile_resetTouch(); break;
		default: onButton_genericEntries(btn);
	}
}

static struct MenuEntry menu_touch_entries[] = {
	(MenuEntry){.name = "通用", 				.type = HEADER_TYPE},
	(MenuEntry){.name = "滑动时长", 		.icn = ICON_SWIPE,	.dataPE = &profile.entries[PR_TO_SWIPE_DURATION]},
	(MenuEntry){.name = "滑动等待超时", 	.icn = ICON_SWIPE,	.dataPE = &profile.entries[PR_TO_SWIPE_WAIT_TIMEOUT]},
	(MenuEntry){.name = "智能滑动灵敏度",.icn = ICON_SWIPE,	.dataPE = &profile.entries[PR_TO_SWIPE_SMART_SENS]},
	(MenuEntry){.name = "互换触摸板", 		.icn = ICON_BT,		.dataPE = &profile.entries[PR_TO_SWAP]},
	(MenuEntry){.name = "绘制指针", 		.type = HEADER_TYPE},
	(MenuEntry){.name = "触摸点", 			.icn = ICON_TOUCH,	.dataPE = &profile.entries[PR_TO_DRAW_POINT]},
	(MenuEntry){.name = "滑动", 				.icn = ICON_SWIPE,	.dataPE = &profile.entries[PR_TO_DRAW_SWIPE]},
	(MenuEntry){.name = "智能滑动", 			.icn = ICON_SWIPE,	.dataPE = &profile.entries[PR_TO_DRAW_SMART_SWIPE]},
	(MenuEntry){.name = "原生", 				.icn = ICON_TOUCH,	.dataPE = &profile.entries[PR_TO_DRAW_NATIVE]}};
static struct Menu menu_touch = (Menu){
	.id = MENU_TOUCH_ID, 
	.parent = MENU_MAIN_PROFILE_ID,
	.name = "$F 配置 > 触摸", 
	.footer = 	"$<$>${$}切换 $S重置 $;全部重置     "
				"$X返回                          $:关闭",
	.onButton = onButton_touch,
	.num = SIZE(menu_touch_entries), 
	.entries = menu_touch_entries};

void menu_initTouch(){
	gui_registerMenu(&menu_touch);
}