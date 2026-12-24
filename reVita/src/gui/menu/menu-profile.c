#include <vitasdkkern.h>
#include "../../common.h"
#include "../../main.h"
#include "../../fio/settings.h"
#include "../gui.h"
#include "../rendererv.h"
#include "menu.h"

enum PROFILE_ACTIONS{
	PROFILE_GLOBAL_SAVE = 0,
	PROFILE_GLOBAL_LOAD,
	PROFILE_GLOBAL_RESET,
	PROFILE_SHARED_SAVE,
	PROFILE_SHARED_LOAD,
	PROFILE_SHARED_DELETE,
	PROFILE_LOCAL_SAVE,
	PROFILE_LOCAL_LOAD,
	PROFILE_LOCAL_RESET,
	PROFILE_LOCAL_DELETE
};

void onButton_profiles(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_CROSS:
			switch (gui_getEntry()->dataUint){
				case PROFILE_LOCAL_SAVE:   
					profile_saveLocal(); 
					isSafeBoot = false;
					gui_popupShowSuccess("$G 配置已保存", gui_titleName(profile.titleid), TTL_POPUP_SHORT);
					break;
				case PROFILE_LOCAL_LOAD:   
					profile_loadLocal(); 
					gui_popupShowSuccess("$H 配置已加载", gui_titleName(profile.titleid), TTL_POPUP_SHORT);
					break;
				case PROFILE_LOCAL_RESET:  
					profile_resetLocal(); 
					gui_popupShowSuccess("$J 配置已重置", gui_titleName(profile.titleid), TTL_POPUP_SHORT);
					break;
				case PROFILE_LOCAL_DELETE: 
					profile_deleteLocal(); 
					gui_popupShowSuccess("$J 配置已删除", gui_titleName(profile.titleid), TTL_POPUP_SHORT);
					break;
				case PROFILE_GLOBAL_SAVE:  
					profile_saveAsGlobal();
					gui_popupShowSuccess("$G 配置已保存", "为全局默认", TTL_POPUP_SHORT); 
					break;
				case PROFILE_GLOBAL_LOAD:  
					profile_loadFromGlobal();
					gui_popupShowSuccess("$H 配置已加载", "来自全局默认", TTL_POPUP_SHORT);
					break;
				case PROFILE_GLOBAL_RESET: 
					profile_resetGlobal();
					gui_popupShowSuccess("$J 配置已重置", "全局默认", TTL_POPUP_SHORT); 
					break;
				case PROFILE_SHARED_SAVE:  
					profile_saveAsShared();
					gui_popupShowSuccess("$G 配置已保存", "为共享", TTL_POPUP_SHORT); 
					break;
				case PROFILE_SHARED_LOAD:  
					profile_loadFromShared(); 
					gui_popupShowSuccess("$H 配置已加载", "来自共享", TTL_POPUP_SHORT);
					break;
				case PROFILE_SHARED_DELETE:
					profile_deleteShared();
					gui_popupShowSuccess("$J 配置已删除", "共享", TTL_POPUP_SHORT);
					break;
				default: break;
			}
			break;
		default: onButton_generic(btn);
	}
}

void onDrawEntry_profileName(int x, int y, MenuEntry* me, bool isSelected, bool hasHeaders){
    gui_setColorHeader(isSelected);
	rendererv_drawStringF(L_1, y, "%s [%s]%s", me->name, gui_titleName(titleid), isSecondaryProfileLoaded ? "（副）" : "");
}

static struct MenuEntry menu_profiles_entries[] = {
	(MenuEntry){.name = "本地", .type = HEADER_TYPE, .onDraw = onDrawEntry_profileName},
	(MenuEntry){.name = "$G 保存", .desc = "把当前配置保存为本游戏的本地配置", .dataUint = PROFILE_LOCAL_SAVE},
	(MenuEntry){.name = "$H 加载", .desc = "加载本游戏的本地配置", .dataUint = PROFILE_LOCAL_LOAD},
	(MenuEntry){.name = "$J 重置", .desc = "把本游戏配置恢复为默认", .dataUint = PROFILE_LOCAL_RESET},
	(MenuEntry){.name = "$J 删除", .desc = "删除本游戏的本地配置文件", .dataUint = PROFILE_LOCAL_DELETE},
	(MenuEntry){.name = "全局默认", .type = HEADER_TYPE},
	(MenuEntry){.name = "$G 存为全局默认", .desc = "把当前配置存为全局默认配置", .dataUint = PROFILE_GLOBAL_SAVE},
	(MenuEntry){.name = "$H 从全局默认加载", .desc = "用全局默认配置覆盖当前配置", .dataUint = PROFILE_GLOBAL_LOAD},
	(MenuEntry){.name = "$J 重置全局默认", .desc = "把全局默认配置恢复为默认", .dataUint = PROFILE_GLOBAL_RESET},
	(MenuEntry){.name = "共享", .type = HEADER_TYPE},
	(MenuEntry){.name = "$G 存为共享配置", .desc = "把当前配置存为共享配置", .dataUint = PROFILE_SHARED_SAVE},
	(MenuEntry){.name = "$H 从共享配置加载", .desc = "从共享配置载入到当前游戏", .dataUint = PROFILE_SHARED_LOAD},
	(MenuEntry){.name = "$J 重置共享配置", .desc = "删除共享配置", .dataUint = PROFILE_SHARED_DELETE}};
static struct Menu menu_profiles = (Menu){
	.id = MENU_PROFILE_ID, 
	.parent = MENU_MAIN_PROFILE_ID,
	.name = "$/ 配置 > 管理配置", 
	.footer = 	"$C选择                 $X返回 $:关闭",
	.onButton = onButton_profiles,
	.num = SIZE(menu_profiles_entries), 
	.entries = menu_profiles_entries};

void menu_initProfile(){
	gui_registerMenu(&menu_profiles);
}