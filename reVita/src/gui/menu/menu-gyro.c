#include <vitasdkkern.h>
#include "../../main.h"
#include "../../common.h"
#include "../../sysactions.h"
#include "../../fio/settings.h"
#include "../gui.h"
#include "menu.h"

#define COMMAND_TYPE        -4

char* STR_DEADBAND[3] = {
	"关闭",
	"开启", 
	"跟随游戏" 
};

void onButton_gyro(uint32_t btn){
	switch (btn) {
		case SCE_CTRL_SELECT: profile_resetGyro(); break;
		case SCE_CTRL_CROSS:
			if (gui_getEntry()->type == COMMAND_TYPE 
					&& gui_getEntry()->dataUint == REMAP_SYS_CALIBRATE_MOTION){
				sysactions_calibrateMotion();
			}
			break;
		default: 
			if (gui_getEntry()->type == COMMAND_TYPE)
				onButton_generic(btn);
			else
				onButton_genericEntries(btn);
			break;
	}
}

static struct MenuEntry menu_gyro_entries[] = {
	(MenuEntry){.name = "通用", .type = HEADER_TYPE},
	(MenuEntry){.name = "$t 使用 DS34 体感", .desc = "允许 DS3/DS4 手柄的体感输入", .dataPE = &profile.entries[PR_GY_DS4_MOTION]},
	(MenuEntry){.name = "$u 摇杆自动死区", .desc = "按体感偏移自动调整摇杆死区", .dataPE = &profile.entries[PR_GY_ANALOG_DEADZONE]},
	(MenuEntry){.name = "$Q 死区带宽", .desc = "死区补偿带宽：关闭/开启/跟随游戏", .dataPE = &profile.entries[PR_GY_DEADBAND], .dataPEStr = STR_DEADBAND},
	(MenuEntry){.name = "灵敏度", .type = HEADER_TYPE},
	(MenuEntry){.name = "$q X 轴", .desc = "体感 X 轴灵敏度", .dataPE = &profile.entries[PR_GY_SENSITIVITY_X]},
	(MenuEntry){.name = "$w Y 轴", .desc = "体感 Y 轴灵敏度", .dataPE = &profile.entries[PR_GY_SENSITIVITY_Y]},
	(MenuEntry){.name = "$E Z 轴", .desc = "体感 Z 轴灵敏度", .dataPE = &profile.entries[PR_GY_SENSITIVITY_Z]},
	(MenuEntry){.name = "摇杆死区", .type = HEADER_TYPE},
	(MenuEntry){.name = "$q X 轴", .desc = "体感 X 轴死区", .dataPE = &profile.entries[PR_GY_DEADZONE_X]},
	(MenuEntry){.name = "$w Y 轴", .desc = "体感 Y 轴死区", .dataPE = &profile.entries[PR_GY_DEADZONE_Y]},
	(MenuEntry){.name = "$E Z 轴", .desc = "体感 Z 轴死区", .dataPE = &profile.entries[PR_GY_DEADZONE_Z]},
	(MenuEntry){.name = "反向死区 (用于$U摇杆)", .type = HEADER_TYPE},
	(MenuEntry){.name = "$q X 轴", .desc = "反向死区 X 轴补偿量", .dataPE = &profile.entries[PR_GY_ANTIDEADZONE_X]},
	(MenuEntry){.name = "$w Y 轴", .desc = "反向死区 Y 轴补偿量", .dataPE = &profile.entries[PR_GY_ANTIDEADZONE_Y]},
	(MenuEntry){.name = "$E Z 轴", .desc = "反向死区 Z 轴补偿量", .dataPE = &profile.entries[PR_GY_ANTIDEADZONE_Z]},
	(MenuEntry){.name = "校准 (用于$Y飞行/竞速)", .type = HEADER_TYPE},
	(MenuEntry){.name = "$E 立即校准", .desc = "按当前姿态立即校准体感零点", .type = COMMAND_TYPE, .dataUint = REMAP_SYS_CALIBRATE_MOTION},
	(MenuEntry){.name = "$q X 轴", .desc = "X 轴校准偏移量", .dataPE = &profile.entries[PR_GY_CALIBRATION_X]},
	(MenuEntry){.name = "$w Y 轴", .desc = "Y 轴校准偏移量", .dataPE = &profile.entries[PR_GY_CALIBRATION_Y]},
	(MenuEntry){.name = "$E Z 轴", .desc = "Z 轴校准偏移量", .dataPE = &profile.entries[PR_GY_CALIBRATION_Z]}};
static struct Menu menu_gyro = (Menu){
	.id = MENU_GYRO_ID, 
	.parent = MENU_MAIN_PROFILE_ID,
	.name = "$Q 配置 > 陀螺仪", 
	.footer = 	"$<$>${$}切换 $S重置 $;全部重置     "
				"$X返回                          $:关闭",
	.onButton = onButton_gyro,
	.num = SIZE(menu_gyro_entries), 
	.entries = menu_gyro_entries};

void menu_initGyro(){
	gui_registerMenu(&menu_gyro);
}