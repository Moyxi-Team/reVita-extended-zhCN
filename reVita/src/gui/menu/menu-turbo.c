#include <vitasdkkern.h>
#include "../../main.h"
#include "../../common.h"
#include "../../fio/settings.h"
#include "../gui.h"
#include "menu.h"

void onButton_turbo(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_SELECT: profile_resetTurbo(); break;
		default: onButton_genericEntries(btn);
	}
}

static struct MenuEntry menu_turbo_entries[] = {
	(MenuEntry){.name = "慢", .desc = "连发速度：慢，按住按键时触发间隔最长", 	.icn = ICON_TURBO_SLOW,  	.dataPE = &profile.entries[PR_TU_SLOW]},
	(MenuEntry){.name = "中", .desc = "连发速度：中，触发间隔适中", 	.icn = ICON_TURBO_MED,  	.dataPE = &profile.entries[PR_TU_MEDIUM]},
	(MenuEntry){.name = "快", .desc = "连发速度：快，按住按键时触发间隔最短", 	.icn = ICON_TURBO_FAST,  	.dataPE = &profile.entries[PR_TU_FAST]}};
static struct Menu menu_turbo = (Menu){
	.id = MENU_TURBO_ID, 
	.parent = MENU_MAIN_PROFILE_ID,
	.name = "$K 配置 > 连发", 
	.footer = 	"$<$>${$}切换 $S重置 $;全部重置     "
				"$X返回                          $:关闭",
	.onButton = onButton_turbo,
	.num = SIZE(menu_turbo_entries), 
	.entries = menu_turbo_entries};

void menu_initTurbo(){
	gui_registerMenu(&menu_turbo);
}