#include <vitasdkkern.h>
#include "../../main.h"
#include "../../sysactions.h"
#include "../../common.h"
#include "../../fio/settings.h"
#include "../../fio/theme.h"
#include "../gui.h"
#include "../rendererv.h"
#include "menu.h"

void onButton_main(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_CROSS:
			gui_openMenu(gui_menu->entries[gui_menu->idx].dataUint);
			gui_setIdx(0);
			break;
		case SCE_CTRL_CIRCLE:
			gui_close();
			remap_setup();
			break;
		case SCE_CTRL_SELECT:
			settings[SETT_REMAP_ENABLED].v.b = !settings[SETT_REMAP_ENABLED].v.b;
			break;
		default: onButton_generic(btn);
	}
}

void onButton_main_submenu(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_CROSS:
			gui_openMenu(gui_menu->entries[gui_menu->idx].dataUint);
			gui_setIdx(0);
			break;
		default: onButton_generic(btn);
	}
}

void onButton_main_profile(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_SELECT:
			sysactions_toggleSecondary();
			break;
		default: onButton_main_submenu(btn);
	}
}

void onDrawHeader_main(){
	rendererv_drawStringF(L_0, 3, "     reVita %s", VERSION);
	gui_drawStringFRight(0, 2, isSecondaryProfileLoaded ? "%s（副）" : "%s", gui_titleName(titleid));
	if (settings[SETT_REMAP_ENABLED].v.b){
		rendererv_setColor(theme[COLOR_SUCCESS]);
		rendererv_drawStringF(L_0, 3, "$~$`", VERSION);
	} else {
		rendererv_setColor(theme[COLOR_DANGER]);
		rendererv_drawStringF(L_0, 3, "$@$#", VERSION);
	}
}

void onDrawHeader_main_profile(){
	rendererv_drawString(L_0, 3, gui_menu->name);
	gui_drawStringFRight(0, 2, isSecondaryProfileLoaded ? "%s（副）" : "%s", gui_titleName(titleid));
}

static struct MenuEntry menu_main_profile_entries[] = {
	(MenuEntry){.name = "映射规则", .desc = "进入本游戏的按键映射规则编辑", 		.dataUint = MENU_REMAP_ID, 			.icn = ICON_BTN_CROSS},
	(MenuEntry){.name = "摇杆", .desc = "调整摇杆死区与轴向参数，改善漂移", 	.dataUint = MENU_ANALOG_ID, 		.icn = ICON_LS_UP},
	(MenuEntry){.name = "触摸", .desc = "调整触摸滑动参数与前后触摸板互换", 			.dataUint = MENU_TOUCH_ID, 			.icn = ICON_FT},
	(MenuEntry){.name = "陀螺仪", .desc = "体感陀螺仪的灵敏度、死区与校准", 		.dataUint = MENU_GYRO_ID, 			.icn = ICON_GY_ROLLLEFT},
	(MenuEntry){.name = "手柄", .desc = "外接手柄与虚拟 PS4 手柄设置",		.dataUint = MENU_CONTROLLER_ID, 	.icn = ICON_BTN_DS4TOUCH},
	(MenuEntry){.name = "连发", .desc = "设置连发速度档位：慢/中/快", 			.dataUint = MENU_TURBO_ID, 			.icn = ICON_TURBO_SLOW},
	(MenuEntry){.name = "兼容性", .desc = "兼容开关：系统按键、按键缓冲、延迟启动",		.dataUint = MENU_MORE_ID, 			.icn = ICON_CONFIG},
	(MenuEntry){.name = "管理配置", .desc = "保存、加载或重置本游戏与全局配置", 	.dataUint = MENU_PROFILE_ID, 		.icn = ICON_MENU_STORAGE}};
static struct Menu menu_main_profile = (Menu){
	.id = MENU_MAIN_PROFILE_ID, 
	.parent = MENU_MAIN_ID,
	.name = "$X 配置",
	.footer = 	"$C选择 $X返回 $;副配置     $:关闭",
	.onButton = onButton_main_profile,
	.onDrawHeader = onDrawHeader_main_profile,
	.num = SIZE(menu_main_profile_entries), 
	.entries = menu_main_profile_entries};

static struct MenuEntry menu_main_settings_entries[] = {
	(MenuEntry){.name = "全局", .desc = "插件启停、自动保存、动画、主题等设置", 			.dataUint = MENU_SETT_ID, 			.icn = ICON_MENU_SETTINGS},
	(MenuEntry){.name = "弹窗", .desc = "控制各类弹窗提示是否显示", 			.dataUint = MENU_POPUP_ID, 			.icn = ICON_POPUP},
	(MenuEntry){.name = "热键", .desc = "设置打开菜单与系统操作的热键", 			.dataUint = MENU_HOTKEYS_ID, 		.icn = ICON_CONFIG}};
static struct Menu menu_main_settings = (Menu){
	.id = MENU_MAIN_SETTINGS_ID, 
	.parent = MENU_MAIN_ID,
	.name = "$| 设置",
	.footer = 	"$C选择 $X返回                 $:关闭",
	.onButton = onButton_main_submenu,
	.num = SIZE(menu_main_settings_entries), 
	.entries = menu_main_settings_entries};

static struct MenuEntry menu_main_developer_entries[] = {
	(MenuEntry){.name = "显示钩子", .desc = "调试用：查看插件已挂钩的函数", 		.dataUint = MENU_HOKS_ID, 			.icn = ICON_MENU_BUG},
	(MenuEntry){.name = "显示按键", .desc = "调试用：在画面显示当前按下的按键", 	.dataUint = MENU_DEBUG_BUTTONS_ID, 	.icn = ICON_MENU_BUG}};
static struct Menu menu_main_developer = (Menu){
	.id = MENU_MAIN_DEVELOPER_ID, 
	.parent = MENU_MAIN_ID,
	.name = "$b 开发者",
	.footer = 	"$C选择 $X返回                 $:关闭",
	.onButton = onButton_main_submenu,
	.num = SIZE(menu_main_developer_entries), 
	.entries = menu_main_developer_entries};

static struct MenuEntry menu_main_entries[] = {
	(MenuEntry){.name = "配置", .desc = "进入本游戏的按键映射与手柄配置", 			.dataUint = MENU_MAIN_PROFILE_ID, 	.icn = ICON_BTN_CROSS},
	(MenuEntry){.name = "设置", .desc = "全局设置：主题、动画、热键等", 		.dataUint = MENU_MAIN_SETTINGS_ID, 	.icn = ICON_MENU_SETTINGS},
	(MenuEntry){.name = "存档管理", .desc = "备份、还原或删除本游戏的存档", 	.dataUint = MENU_SAVEMANAGER_ID, 	.icn = ICON_MENU_STORAGE},
	(MenuEntry){.name = "开发者", .desc = "调试功能，普通使用无需修改", 		.dataUint = MENU_MAIN_DEVELOPER_ID, .icn = ICON_MENU_BUG},
	(MenuEntry){.name = "制作名单", .desc = "查看插件作者与致谢名单", 			.dataUint = MENU_CREDITS_ID, 		.icn = ICON_MENU_CREDITS}};
static struct Menu menu_main = (Menu){
	.id = MENU_MAIN_ID, 
	.name = "$P 主菜单",
	.footer = 	"$C选择 $;开关             $X$:关闭",
	.onButton = onButton_main,
	.onDrawHeader = onDrawHeader_main,
	.num = SIZE(menu_main_entries), 
	.entries = menu_main_entries};

void menu_initMain(){
	gui_registerMenu(&menu_main);
	gui_registerMenu(&menu_main_profile);
	gui_registerMenu(&menu_main_settings);
	gui_registerMenu(&menu_main_developer);
}