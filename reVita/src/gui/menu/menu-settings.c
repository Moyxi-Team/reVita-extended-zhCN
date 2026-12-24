#include <vitasdkkern.h>
#include "../../common.h"
#include "../../fio/settings.h"
#include "../../fio/theme.h"
#include "../gui.h"
#include "menu.h"

char* STR_THEME[THEME__NUM] = {
	"DARK",
	"LIGHT"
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
	(MenuEntry){.name = "插件已启用", 			.icn = ICON_MENU_SETTINGS,  .dataPE = &settings[SETT_REMAP_ENABLED]},
	(MenuEntry){.name = "关闭时保存配置", 	.icn = ICON_MENU_SETTINGS,  .dataPE = &settings[SETT_AUTOSAVE]},
	(MenuEntry){.name = "动画", 				.icn = ICON_MENU_SETTINGS,  .dataPE = &settings[SETT_ANIMATION]},
	(MenuEntry){.name = "传导热键", 		.icn = ICON_MENU_SETTINGS,  .dataPE = &settings[SETT_NONINTRUSIVE_HOTKEYS]},
	(MenuEntry){.name = "主题", 					.icn = ICON_MENU_SETTINGS,  .dataPE = &settings[SETT_THEME], .dataPEStr = STR_THEME}};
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
	(MenuEntry){.name = "允许弹窗", 	.dataPE = &settings[POP_ALL]},
	(MenuEntry){.name = "逐项弹窗开关", 	.type = HEADER_TYPE},
	(MenuEntry){.name = "开关 RemaPSV2", 	.dataPE = &settings[POP_REVITA]},
	(MenuEntry){.name = "RemaPSV2 就绪", 	.dataPE = &settings[POP_READY]},
	(MenuEntry){.name = "RemaPSV2 加载中", .dataPE = &settings[POP_LOADING]},
	(MenuEntry){.name = "配置保存", 	.dataPE = &settings[POP_SAVE]},
	(MenuEntry){.name = "配置加载", 	.dataPE = &settings[POP_LOAD]},
	(MenuEntry){.name = "切换副配置", .dataPE = &settings[POP_SECONDARY]},
	(MenuEntry){.name = "亮度", 		.dataPE = &settings[POP_BRIGHTNESS]},
	(MenuEntry){.name = "结束应用", .dataPE = &settings[POP_KILL]}};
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