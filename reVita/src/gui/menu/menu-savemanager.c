#include <vitasdkkern.h>
#include "../../common.h"
#include "../../main.h"
#include "../../sysactions.h"
#include "../../fio/settings.h"
#include "../gui.h"
#include "../renderer.h"
#include "../rendererv.h"
#include "menu.h"

enum SAVEMANAGER_ACTIONS{
	SAVEMANAGER_BACKUP = 0,
	SAVEMANAGER_RESTORE,
	SAVEMANAGER_CLEAR,
	SAVEMANAGER_CLEAR_ALL
};

void onButton_savemanager(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_CROSS:
			switch (gui_getEntry()->dataUint){
				case SAVEMANAGER_BACKUP:   	sysactions_saveBackup(); break;
				case SAVEMANAGER_RESTORE:   sysactions_saveRestore(); break;
				case SAVEMANAGER_CLEAR: 	sysactions_saveDelete(); break;
				case SAVEMANAGER_CLEAR_ALL: sysactions_saveDeleteAll(); break;
				default: break;
			}
			break;
		default: onButton_generic(btn);
	}
}

void onDrawEntry_saveName(int x, int y, MenuEntry* me, bool isSelected, bool hasHeaders){
    gui_setColorHeader(isSelected);

	rendererv_drawStringF(L_1, y, gui_titleName(titleid));
}

static struct MenuEntry menu_savemanager_entries[] = {
	(MenuEntry){.name = "", 						.type = HEADER_TYPE, .onDraw = onDrawEntry_saveName},
	(MenuEntry){.name = "$G 备份", .desc = "备份本游戏的存档", 				.dataUint = SAVEMANAGER_BACKUP},
	(MenuEntry){.name = "$H 还原", .desc = "用备份还原本游戏的存档", 				.dataUint = SAVEMANAGER_RESTORE},
	(MenuEntry){.name = "$J 删除备份", .desc = "删除本游戏的存档备份", 		.dataUint = SAVEMANAGER_CLEAR},
	(MenuEntry){.name = "更多", 					.type = HEADER_TYPE},
	(MenuEntry){.name = "$J 清除全部备份", .desc = "删除所有游戏的全部存档备份", 	.dataUint = SAVEMANAGER_CLEAR_ALL}};
static struct Menu menu_savemanager = (Menu){
	.id = MENU_SAVEMANAGER_ID, 
	.parent = MENU_MAIN_ID,
	.name = "$/ 存档管理", 
	.footer = 	"$C选择                 $X返回 $:关闭",
	.onButton = onButton_savemanager,
	.num = SIZE(menu_savemanager_entries), 
	.entries = menu_savemanager_entries};

void menu_initSavemanager(){
	gui_registerMenu(&menu_savemanager);
}