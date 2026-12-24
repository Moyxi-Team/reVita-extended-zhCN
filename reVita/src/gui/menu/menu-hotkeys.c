#include <vitasdkkern.h>
#include "../../common.h"
#include "../../fio/hotkeys.h"
#include "../../fio/theme.h"
#include "../gui.h"
#include "menu.h"

void onButton_hotkeys(uint32_t btn){
	ProfileEntry* pe = gui_getEntry()->dataPEButton;
	switch (btn) {
		case SCE_CTRL_CROSS:
			gui_openMenuSmartPtr(MENU_PICK_BUTTON_ID, 
				gui_menu->id, gui_menu->id, &pe->v.u); 
			break;		
		case SCE_CTRL_TRIANGLE:
			gui_getEntry()->dataPEButton->v.u = 0;
			break;
		case SCE_CTRL_SQUARE: hotkeys_reset(pe->id); break;
		case SCE_CTRL_SELECT: hotkeys_resetAll(); break;
		case SCE_CTRL_CIRCLE: 
			hotkeys_save(); 
			gui_popupShowSuccess("$G 保存热键", "完成", TTL_POPUP_SHORT);
			gui_openMenuPrev();
			break;
		default: onButton_generic(btn);break;
	}
}

static struct MenuEntry menu_hotkeys_entries[] = {
	(MenuEntry){.name = "reVita 扩展版", 				.type = HEADER_TYPE},
	(MenuEntry){.name = "打开菜单", .desc = "按下后呼出本菜单", 			.dataPEButton = &hotkeys[HOTKEY_MENU]},
	(MenuEntry){.name = "安全启动", .desc = "以安全模式启动，跳过已加载的配置", 			.dataPEButton = &hotkeys[HOTKEY_SAFE_START]},
	(MenuEntry){.name = "切换状态", .desc = "快速开启或关闭按键映射", 		.dataPEButton = &hotkeys[HOTKEY_REMAPS_TOOGLE]},
	(MenuEntry){.name = "重置配置", .desc = "清空本游戏的按键映射配置",				.dataPEButton = &hotkeys[HOTKEY_PROFILE_LOCAL_RESET]},
	(MenuEntry){.name = "从共享导入配置", .desc = "把共享配置导入到本游戏",	.dataPEButton = &hotkeys[HOTKEY_PROFILE_SHARED_LOAD]},
	(MenuEntry){.name = "切换副配置", .desc = "在主副两套配置之间切换",		.dataPEButton = &hotkeys[HOTKEY_PROFILE_TOGGLE_SECONDARY]},
	(MenuEntry){.name = "系统", 				.type = HEADER_TYPE},
	(MenuEntry){.name = "软重启", .desc = "只重启当前应用，不重启系统", 			.dataPEButton = &hotkeys[HOTKEY_RESET_SOFT]},
	(MenuEntry){.name = "重启", .desc = "重启整台主机", 				.dataPEButton = &hotkeys[HOTKEY_RESET_COLD]},
	(MenuEntry){.name = "关机", .desc = "关闭主机电源", 			.dataPEButton = &hotkeys[HOTKEY_STANDBY]},
	(MenuEntry){.name = "待机", .desc = "进入待机，可随时唤醒", 				.dataPEButton = &hotkeys[HOTKEY_SUSPEND]},
	(MenuEntry){.name = "关闭屏幕", .desc = "仅关闭屏幕，按键即可唤醒", 			.dataPEButton = &hotkeys[HOTKEY_DISPLAY_OFF]},
	(MenuEntry){.name = "结束应用", .desc = "强制结束当前运行的游戏", 			.dataPEButton = &hotkeys[HOTKEY_KILL_APP]},
	(MenuEntry){.name = "亮度 +", .desc = "提高屏幕亮度", 		.dataPEButton = &hotkeys[HOTKEY_BRIGHTNESS_INC]},
	(MenuEntry){.name = "亮度 -", .desc = "降低屏幕亮度", 		.dataPEButton = &hotkeys[HOTKEY_BRIGHTNESS_DEC]},
	(MenuEntry){.name = "存档", 			.type = HEADER_TYPE},
	(MenuEntry){.name = "备份", .desc = "备份当前游戏的存档", 				.dataPEButton = &hotkeys[HOTKEY_SAVE_BACKUP]},
	(MenuEntry){.name = "还原", .desc = "用备份覆盖当前存档", 				.dataPEButton = &hotkeys[HOTKEY_SAVE_RESTORE]},
	(MenuEntry){.name = "删除备份", .desc = "删除本游戏的存档备份",		.dataPEButton = &hotkeys[HOTKEY_SAVE_DELETE]},
	(MenuEntry){.name = "陀螺仪", 			.type = HEADER_TYPE},
	(MenuEntry){.name = "校准", .desc = "重新校准体感陀螺仪零点", 			.dataPEButton = &hotkeys[HOTKEY_MOTION_CALIBRATE]}};
static struct Menu menu_hotkeys = (Menu){
	.id = MENU_HOTKEYS_ID, 
	.parent = MENU_MAIN_SETTINGS_ID,
	.name = "$c 设置 > 热键", 
	.footer = 	"$C选择 $T清除 $S重置 $;全部重置   "
				"$X返回                          $:关闭",
	.onButton = onButton_hotkeys,
	.num = SIZE(menu_hotkeys_entries), 
	.entries = menu_hotkeys_entries};

void menu_initHotkeys(){
	gui_registerMenu(&menu_hotkeys);
}
