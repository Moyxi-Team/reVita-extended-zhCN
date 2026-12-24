#include <vitasdkkern.h>
#include "../../common.h"
#include "../../fio/settings.h"
#include "../../fio/theme.h"
#include "../gui.h"
#include "menu.h"

char* STR_THEME[THEME__NUM] = {
	"深色",
	"浅色"
};

void onButton_popup(uint32_t btn){
	int8_t id = gui_getEntry()->dataPE->id;
	switch (btn) {
		case SCE_CTRL_RIGHT: profile_inc(&settings[id], 1); break;
		case SCE_CTRL_LEFT: profile_dec(&settings[id], 1); break;
		case SCE_CTRL_SQUARE: settings_reset(id); break;
		case SCE_CTRL_SELECT: settings_resetAllPopups(); break;
		case SCE_CTRL_CIRCLE: 
			settings_save();
			gui_popupShowSuccess("$G 保存弹窗设置", "完成", TTL_POPUP_SHORT);
			gui_openMenuParent();
			break;
		case SCE_CTRL_START: 
			settings_save();
			gui_popupShowSuccess("$G 保存弹窗设置", "完成", TTL_POPUP_SHORT);
		default: onButton_genericEntries(btn); break;
	}
}

void onButton_settings(uint32_t btn){
	int8_t id = gui_getEntry()->dataPE->id;
	switch (btn) {
		case SCE_CTRL_RIGHT: profile_inc(&settings[id], 1); break;
		case SCE_CTRL_LEFT: profile_dec(&settings[id], 1); break;
		case SCE_CTRL_SQUARE: settings_reset(id); break;
		case SCE_CTRL_SELECT: 
			settings_resetAll(); 
			break;
		case SCE_CTRL_CIRCLE: 
			settings_save();
			gui_popupShowSuccess("$G 保存设置", "完成", TTL_POPUP_SHORT);
			gui_openMenuParent();
			break;
		case SCE_CTRL_START: 
			settings_save();
			gui_popupShowSuccess("$G 保存设置", "完成", TTL_POPUP_SHORT);
		default: onButton_genericEntries(btn); break;
	}
	if (id == SETT_THEME || btn == SCE_CTRL_SELECT) 
		theme_load(settings[SETT_THEME].v.u);
}

struct MenuEntry menu_settings_entries[] = {
	(MenuEntry){.name = "插件已启用", .desc = "总开关：关闭后插件不再接管按键", 			.icn = ICON_MENU_SETTINGS,  .dataPE = &settings[SETT_REMAP_ENABLED]},
	(MenuEntry){.name = "关闭时保存配置", .desc = "关闭菜单时自动保存当前配置", 	.icn = ICON_MENU_SETTINGS,  .dataPE = &settings[SETT_AUTOSAVE]},
	(MenuEntry){.name = "动画", .desc = "菜单开关动画，关闭可加快响应", 				.icn = ICON_MENU_SETTINGS,  .dataPE = &settings[SETT_ANIMATION]},
	(MenuEntry){.name = "传导热键", .desc = "热键不拦截游戏按键，避免影响操作", 		.icn = ICON_MENU_SETTINGS,  .dataPE = &settings[SETT_NONINTRUSIVE_HOTKEYS]},
	(MenuEntry){.name = "主题", .desc = "菜单配色：深色或浅色", 					.icn = ICON_MENU_SETTINGS,  .dataPE = &settings[SETT_THEME], .dataPEStr = STR_THEME}};
static struct Menu menu_settings = (Menu){
	.id = MENU_SETT_ID, 
	.parent = MENU_MAIN_SETTINGS_ID,
	.name = "$| 设置 > 全局", 
	.footer = 	"$<$>${$}切换 $S重置 $;全部重置     "
				"$X返回                          $:关闭",
	.onButton = onButton_settings,
	.num = SIZE(menu_settings_entries), 
	.entries = menu_settings_entries};

static struct MenuEntry menu_popup_entries[] = {
	(MenuEntry){.name = "通用", 			.type = HEADER_TYPE},
	(MenuEntry){.name = "允许弹窗", .desc = "总开关：关闭后不显示任何弹窗", 	.dataPE = &settings[POP_ALL]},
	(MenuEntry){.name = "逐项弹窗开关", 	.type = HEADER_TYPE},
	(MenuEntry){.name = "开关 RemaPSV2", .desc = "映射开关状态变化时提示", 	.dataPE = &settings[POP_REVITA]},
	(MenuEntry){.name = "RemaPSV2 就绪", .desc = "映射功能就绪时提示", 	.dataPE = &settings[POP_READY]},
	(MenuEntry){.name = "RemaPSV2 加载中", .desc = "映射功能加载中提示", .dataPE = &settings[POP_LOADING]},
	(MenuEntry){.name = "配置保存", .desc = "保存配置成功后的提示", 	.dataPE = &settings[POP_SAVE]},
	(MenuEntry){.name = "配置加载", .desc = "加载配置成功后的提示", 	.dataPE = &settings[POP_LOAD]},
	(MenuEntry){.name = "切换副配置", .desc = "切换副配置后的提示", .dataPE = &settings[POP_SECONDARY]},
	(MenuEntry){.name = "亮度", .desc = "调节屏幕亮度时的提示", 		.dataPE = &settings[POP_BRIGHTNESS]},
	(MenuEntry){.name = "结束应用", .desc = "结束应用前的提示", .dataPE = &settings[POP_KILL]}};
static struct Menu menu_popup = (Menu){
	.id = MENU_POPUP_ID, 
	.parent = MENU_MAIN_SETTINGS_ID,
	.name = "$I 设置 > 弹窗", 
	.footer = 	"$<$>${$}切换 $S重置 $;全部重置     "
				"$X返回                          $:关闭",
	.onButton = onButton_popup,
	.num = SIZE(menu_popup_entries), 
	.entries = menu_popup_entries};

void menu_initSettings(){
	gui_registerMenu(&menu_settings);
	gui_registerMenu(&menu_popup);
}