#include <vitasdkkern.h>
#include "../../main.h"
#include "../../common.h"
#include "../../fio/settings.h"
#include "../../fio/theme.h"
#include "../gui.h"
#include "../renderer.h"
#include "../rendererv.h"
#include "menu.h"

char* getControllerName(int id){
	if 		(id == 	SCE_CTRL_TYPE_UNPAIRED) return "未连接";
	else if (id == 	SCE_CTRL_TYPE_PHY) 		return "本机手柄";
	else if (id == 	SCE_CTRL_TYPE_VIRT) 	return "虚拟手柄";
	else if (id == 	SCE_CTRL_TYPE_DS3) 		return "PS3 手柄";
	else if (id == 	SCE_CTRL_TYPE_DS4) 		return "PS4 手柄";
	else 									return "未知";
}

void onButton_controller(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_SELECT: profile_resetController(); break;
		default: onButton_genericEntries(btn); break;
	}
}

void onDraw_controller(uint menuY){
    int y = menuY;
	SceCtrlPortInfo pi;
	int res = ksceCtrlGetControllerPortInfo(&pi);
	if (res != 0){//Should not ever trigger
		rendererv_setColor(theme[COLOR_DANGER]);
		rendererv_drawString(L_1, y+= CHA_H, "获取手柄信息失败");
		return;
	}

	onDraw_generic(y);

	//Ports stats
	y+=CHA_H * 3;
	rendererv_setColor(theme[COLOR_HEADER]);
	rendererv_drawString(L_1, y+= CHA_H, "已检出手柄:");
	for (int i = 0; i < 5; i++){
		rendererv_setColor((pi.port[i] == SCE_CTRL_TYPE_UNPAIRED) ? theme[COLOR_DANGER] : theme[COLOR_ACTIVE]);
		rendererv_drawStringF(L_2, y += CHA_H, "端口 %i: %s", i, getControllerName(pi.port[i]));
	}
}

static struct MenuEntry menu_controllers_entries[] = {
	(MenuEntry){.name = "$[ 互换 $,$.<>${$}", .desc = "互换按键与方向键、摇杆的对应关系", 		.dataPE = &profile.entries[PR_CO_SWAP_BUTTONS]},
	(MenuEntry){.name = "$t 虚拟 PS4 手柄", .desc = "把 PSV 按键模拟成 PS4 手柄输出", 	.dataPE = &profile.entries[PR_CO_EMULATE_DS4]}};
static struct Menu menu_controller = (Menu){
	.id = MENU_CONTROLLER_ID, 
	.parent = MENU_MAIN_PROFILE_ID,
	.name = "$t 配置 > 手柄", 
	.footer = 	"$<$>${$}切换 $S重置 $;全部重置     "
				"$X返回                          $:关闭",
	.onButton = onButton_controller,
	.onDraw = onDraw_controller,
	.num = SIZE(menu_controllers_entries), 
	.entries = menu_controllers_entries};

void menu_initController(){
	gui_registerMenu(&menu_controller);
}