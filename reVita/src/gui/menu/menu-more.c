#include <vitasdkkern.h>
#include "../../main.h"
#include "../../common.h"
#include "../../fio/settings.h"
#include "../gui.h"
#include "menu.h"

char* STR_MAIN_BUTTON[] = {
	"$C/$X",
	"$X/$C",
	"跟随系统"
};

void onButton_more(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_SELECT: profile_resetMore(); break;
		default: onButton_genericEntries(btn);
	}
}

static struct MenuEntry menu_more_entries[] = {
	(MenuEntry){.name = "可拦截系统按键（慎用）", .desc = "开启后插件可接管系统按键，用于映射 PS 键", .icn = ICON_CONFIG, .dataPE = &profile.entries[PR_MO_SYS_BUTTONS]},
	(MenuEntry){.name = "按键缓冲限1帧（慎用）", .desc = "按键缓冲只保留最新 1 帧，降低延迟", 	.icn = ICON_CONFIG, .dataPE = &profile.entries[PR_MO_LIMIT_BUFFERS]},
	(MenuEntry){.name = "确定/取消键", .desc = "选择圆圈或叉键作为确定键，可跟随系统",			.icn = ICON_CONFIG, .dataPE = &profile.entries[PR_MO_MAIN_BUTTON], .dataPEStr = STR_MAIN_BUTTON},
	(MenuEntry){.name = "延迟启动", .desc = "插件延后生效，避免开机时与系统冲突", 				.icn = ICON_CONFIG, .dataPE = &profile.entries[PR_MO_DELAY_START]},
	(MenuEntry){.name = "防闪屏", .desc = "开关菜单时防止画面闪烁，个别游戏可关闭", 				.icn = ICON_CONFIG, .dataPE = &profile.entries[PR_MO_NO_FLICKER]},
	(MenuEntry){.name = "关闭时清屏", .desc = "关闭菜单后清空一帧画面，消除残影", 		.icn = ICON_CONFIG, .dataPE = &profile.entries[PR_MO_BLANK_FRAME]}};
static struct Menu menu_more = (Menu){
	.id = MENU_MORE_ID, 
	.parent = MENU_MAIN_PROFILE_ID,
	.name = "$| 配置 > 兼容性", 
	.footer = 	"$<$>${$}切换 $S重置 $;全部重置     "
				"$X返回                          $:关闭",
	.onButton = onButton_more,
	.num = SIZE(menu_more_entries), 
	.entries = menu_more_entries};

void menu_initMore(){
	gui_registerMenu(&menu_more);
}