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
	(MenuEntry){.name = "滑动时长", .desc = "滑动判定所需最短时长，单位毫秒", 		.icn = ICON_SWIPE,	.dataPE = &profile.entries[PR_TO_SWIPE_DURATION]},
	(MenuEntry){.name = "滑动等待超时", .desc = "等待下一次滑动的最长时间", 	.icn = ICON_SWIPE,	.dataPE = &profile.entries[PR_TO_SWIPE_WAIT_TIMEOUT]},
	(MenuEntry){.name = "智能滑动灵敏度", .desc = "智能滑动识别灵敏度，越高越易触发",.icn = ICON_SWIPE,	.dataPE = &profile.entries[PR_TO_SWIPE_SMART_SENS]},
	(MenuEntry){.name = "互换触摸板", .desc = "前后触摸板输入互换", 		.icn = ICON_BT,		.dataPE = &profile.entries[PR_TO_SWAP]},
	(MenuEntry){.name = "绘制指针", 		.type = HEADER_TYPE},
	(MenuEntry){.name = "触摸点", .desc = "显示触摸点位置的指针", 			.icn = ICON_TOUCH,	.dataPE = &profile.entries[PR_TO_DRAW_POINT]},
	(MenuEntry){.name = "滑动", .desc = "显示滑动轨迹的指针", 				.icn = ICON_SWIPE,	.dataPE = &profile.entries[PR_TO_DRAW_SWIPE]},
	(MenuEntry){.name = "智能滑动", .desc = "显示智能滑动识别的指针", 			.icn = ICON_SWIPE,	.dataPE = &profile.entries[PR_TO_DRAW_SMART_SWIPE]},
	(MenuEntry){.name = "原生", .desc = "显示系统原生触摸指针", 				.icn = ICON_TOUCH,	.dataPE = &profile.entries[PR_TO_DRAW_NATIVE]}};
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