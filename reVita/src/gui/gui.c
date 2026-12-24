#include <vitasdkkern.h>
#include "../fio/profile.h"
#include "../fio/settings.h"
#include "../fio/hotkeys.h"
#include "../fio/theme.h"
#include "../main.h"
#include "../common.h"
#include "../log.h"
#include "gui.h"
#include "renderer.h"
#include "rendererv.h"
#include "img/icons.h"
#include "menu/menu.h"

#define STR_SIZE                  (39)
#define BLACK 				0xFF000000
#define DELAY_LONGPRESS   	(400##000)	// 0.400 sec
#define DELAY_REPEAT   		 (60##000)	// 0.070 sec
#define DELAY_FOOTER   	 (2##500##000)	// 2     sec
#define DELAY_FOOTER_DESC (4##000##000)	// 说明页停留 4 sec
#define TIME_MUTE_KEYS   (1##000##000)	// 0.333 sec

typedef struct BtnInfo{
	uint32_t btn;
	bool isPressed;
	bool isLongPressed;
	int64_t tickOnPress;
	int64_t tickLastRepeat;
}BtnInfo;
BtnInfo btns[HW_BUTTONS_NUM];

static uint32_t ticker;
static int64_t tickFooter = 0;	//底部提示轮播起点（光标或菜单变化时重置）

//Active emulated touchpoints
static EmulatedTouch et[SCE_TOUCH_PORT_MAX_NUM];
static SceTouchData td[SCE_TOUCH_PORT_MAX_NUM];

const char* STR_BTN_S[HW_BUTTONS_NUM] = {
	"$X", "$C", "$T", "$S", 
	"$^", "$>", "$<", "$v", 
	"$:", "$;", 
	"${", "$}", "$,", "$.", "$(", "$)", 
	"$+", "$-", "$p", "$P", 
	"$t", "$y", "$h" 
};
const char* STR_YN[2] = {
	"否", "是"
};
const char* STR_SWITCH[2] = {
	"$@$#", "$~$`"
};

enum MENU_ID whitelistedMenus[] = {
	MENU_MAIN_ID,
	MENU_MAIN_PROFILE_ID,
	MENU_MAIN_SETTINGS_ID,
	MENU_MAIN_DEVELOPER_ID,
	MENU_ANALOG_ID,
	MENU_TOUCH_ID,
	MENU_TURBO_ID,
	MENU_GYRO_ID,
	MENU_CONTROLLER_ID,
	MENU_MORE_ID,
	MENU_HOKS_ID,
	MENU_DEBUG_BUTTONS_ID,
	MENU_SETT_ID,
	MENU_POPUP_ID,
	MENU_HOTKEYS_ID,
	MENU_CREDITS_ID,
	MENU_PROFILE_ID,
	MENU_SAVEMANAGER_ID,
	MENU_REMAP_ID
};

Menu* menus[MENU_ID__NUM];
Menu* gui_menu;

SceUID mem_uid;
int64_t tickUIOpen = 0;
int64_t tickUIClose = 0;
int64_t tickMenuOpen = 0;
uint8_t gui_isOpen = false;
uint8_t gui_isBlankFrame = false;
uint8_t gui_lines = 10;
static SceUID mutex_gui_uid = -1;
static SceUID mutex_icons_uid = -1;

// Popup params
static char popupHeader[40];
static char popupMessage[40];
static int popupTTL = 0;
static SceInt64 popupTick = -1;
static uint32_t popupColor;
static bool isPopupActive = false;

typedef void (*setColorF)(uint32_t);
typedef void (*drawImageF)(uint32_t, uint32_t, uint32_t, uint32_t, const unsigned char*);

typedef struct DrawnIcon {
	bool enabled;
	uint32_t x;
	uint32_t y;
	uint8_t colorMode;
} DrawnIcon;

static DrawnIcon runtimeIcons[ICON_ID__NUM];

#define ICON_WHITE 0xFFFFFFFF
#define ICON_BTN_BASE 0xFF575757
#define ICON_BTN_BASE_LIGHT 0xFFFFFFFF
#define ICON_STROKE_MODE1 0xFFBDBDBD
#define ICON_STROKE_MODE2 0xFF000000
#define ICON_FILL_CROSS 0xFFE17E76
#define ICON_FILL_CIRCLE 0xFF665FF7
#define ICON_FILL_TRIANGLE 0xFFDFE46B
#define ICON_FILL_SQUARE 0xFFC89DF6

static bool isFaceButtonIcon(ICON_ID icon){
	switch (icon){
		case ICON_BTN_CROSS:
		case ICON_BTN_CIRCLE:
		case ICON_BTN_TRIANGLE:
		case ICON_BTN_SQUARE:
			return true;
		default:
			return false;
	}
}

static bool isPhysicalButtonIcon(ICON_ID icon){
	switch (icon){
		case ICON_BTN_CROSS:
		case ICON_BTN_CIRCLE:
		case ICON_BTN_TRIANGLE:
		case ICON_BTN_SQUARE:
		case ICON_BTN_LEFT:
		case ICON_BTN_RIGHT:
		case ICON_BTN_UP:
		case ICON_BTN_DONW:
		case ICON_BTN_START:
		case ICON_BTN_SELECT:
		case ICON_BTN_L1:
		case ICON_BTN_R1:
		case ICON_BTN_L2:
		case ICON_BTN_R2:
		case ICON_BTN_L3:
		case ICON_BTN_R3:
			return true;
		default:
			return false;
	}
}

static uint8_t normalizeIconColorMode(uint8_t colorMode){
	return colorMode == 2 ? 2 : 1;
}
static uint32_t iconBaseColor(uint8_t colorMode){
	return normalizeIconColorMode(colorMode) == 2 ? ICON_BTN_BASE_LIGHT : ICON_BTN_BASE;
}
static uint32_t iconStrokeColor(uint8_t colorMode){
	return normalizeIconColorMode(colorMode) == 2 ? ICON_STROKE_MODE2 : ICON_STROKE_MODE1;
}
static const unsigned char* buttonStroke(ICON_ID icon){
	switch (icon){
		case ICON_BTN_CROSS:
		case ICON_BTN_CIRCLE:
		case ICON_BTN_TRIANGLE:
		case ICON_BTN_SQUARE: return ICN_BTN_FACE_STROKE;
		case ICON_BTN_LEFT: return ICN_BTN_LEFT_STROKE;
		case ICON_BTN_RIGHT: return ICN_BTN_RIGHT_STROKE;
		case ICON_BTN_UP: return ICN_BTN_UP_STROKE;
		case ICON_BTN_DONW: return ICN_BTN_DONW_STROKE;
		case ICON_BTN_START:
		case ICON_BTN_SELECT: return ICN_BTN_START_STROKE;
		case ICON_BTN_R1:
		case ICON_BTN_R2:
		case ICON_BTN_R3: return ICN_BTN_R1_STROKE;
    case ICON_BTN_L1:
		case ICON_BTN_L2:
		case ICON_BTN_L3: return ICN_BTN_L1_STROKE;
		default: return NULL;
	}
}

static const unsigned char* buttonFill(ICON_ID icon){
	switch (icon){
		case ICON_BTN_CROSS: return ICN_BTN_CROSS_FILL;
		case ICON_BTN_CIRCLE: return ICN_BTN_CIRCLE_FILL;
		case ICON_BTN_TRIANGLE: return ICN_BTN_TRIANGLE_FILL;
		case ICON_BTN_SQUARE: return ICN_BTN_SQUARE_FILL;
		case ICON_BTN_LEFT: return ICN_BTN_LEFT_FILL;
		case ICON_BTN_RIGHT: return ICN_BTN_RIGHT_FILL;
		case ICON_BTN_UP: return ICN_BTN_UP_FILL;
		case ICON_BTN_DONW: return ICN_BTN_DONW_FILL;
		case ICON_BTN_START: return ICN_BTN_START_FILL;
		case ICON_BTN_SELECT: return ICN_BTN_SELECT_FILL;
		case ICON_BTN_L1: return ICN_BTN_L1_FILL;
		case ICON_BTN_R1: return ICN_BTN_R1_FILL;
		case ICON_BTN_L2: return ICN_BTN_L2_FILL;
		case ICON_BTN_R2: return ICN_BTN_R2_FILL;
		case ICON_BTN_L3: return ICN_BTN_L3_FILL;
		case ICON_BTN_R3: return ICN_BTN_R3_FILL;
		default: return NULL;
	}
}

static uint32_t buttonFillColor(ICON_ID icon, uint8_t colorMode){
	if (isFaceButtonIcon(icon)){
		switch (icon){
			case ICON_BTN_CROSS: return ICON_FILL_CROSS;
			case ICON_BTN_CIRCLE: return ICON_FILL_CIRCLE;
			case ICON_BTN_TRIANGLE: return ICON_FILL_TRIANGLE;
			case ICON_BTN_SQUARE: return ICON_FILL_SQUARE;
			default: break;
		}
	}
	return normalizeIconColorMode(colorMode) == 2 ? ICON_BTN_BASE : ICON_WHITE;
}

static void drawIconCommon(setColorF setColor, drawImageF drawImage, uint32_t maxW, uint32_t maxH, ICON_ID icon, int x, int y, uint8_t colorMode){
	if (icon <= ICON_NULL || icon >= ICON_ID__NUM)
		return;
	if (maxW < ICON_W || maxH < ICON_H)
		return;

	x = clamp(x, 0, maxW - ICON_W);
	y = clamp(y, 0, maxH - ICON_H);

	setColor(iconBaseColor(colorMode));
	drawImage(x, y, ICON_W, ICON_H, &ICON[icon * 60]);
	if (isPhysicalButtonIcon(icon)){
		const unsigned char* stroke = buttonStroke(icon);
		if (stroke != NULL){
			setColor(iconStrokeColor(colorMode));
			drawImage(x, y, ICON_W, ICON_H, stroke);
		}
		setColor(buttonFillColor(icon, colorMode));
		drawImage(x, y, ICON_W, ICON_H, buttonFill(icon));
	}
}

void gui_drawIconAtFB(ICON_ID icon, int x, int y){
	drawIconCommon(renderer_setColor, renderer_drawImage, fbWidth, fbHeight, icon, x, y, 1);
}

void gui_drawIconAtFBMode(ICON_ID icon, int x, int y, uint8_t colorMode){
	drawIconCommon(renderer_setColor, renderer_drawImage, fbWidth, fbHeight, icon, x, y, colorMode);
}

void gui_drawIconAtVFB(ICON_ID icon, int x, int y){
	drawIconCommon(rendererv_setColor, rendererv_drawImage, uiWidth, uiHeight, icon, x, y, 1);
}

void gui_drawIconAtVFBMode(ICON_ID icon, int x, int y, uint8_t colorMode){
	drawIconCommon(rendererv_setColor, rendererv_drawImage, uiWidth, uiHeight, icon, x, y, colorMode);
}

void gui_iconDraw(ICON_ID icon, uint32_t x, uint32_t y, uint8_t colorMode){
	if (icon <= ICON_NULL || icon >= ICON_ID__NUM)
		return;
	if (fbWidth < ICON_W || fbHeight < ICON_H)
		return;
	if (mutex_icons_uid >= 0)
		ksceKernelLockMutex(mutex_icons_uid, 1, NULL);
	runtimeIcons[icon].enabled = true;
	runtimeIcons[icon].colorMode = normalizeIconColorMode(colorMode);
	runtimeIcons[icon].x = clamp(x, 0, fbWidth - ICON_W);
	runtimeIcons[icon].y = clamp(y, 0, fbHeight - ICON_H);
	if (mutex_icons_uid >= 0)
		ksceKernelUnlockMutex(mutex_icons_uid, 1);
}

void gui_iconRemove(ICON_ID icon){
	if (icon <= ICON_NULL || icon >= ICON_ID__NUM)
		return;
	if (mutex_icons_uid >= 0)
		ksceKernelLockMutex(mutex_icons_uid, 1, NULL);
	runtimeIcons[icon].enabled = false;
	if (mutex_icons_uid >= 0)
		ksceKernelUnlockMutex(mutex_icons_uid, 1);
}

void gui_iconRemoveAll(){
	if (mutex_icons_uid >= 0)
		ksceKernelLockMutex(mutex_icons_uid, 1, NULL);
	memset(&runtimeIcons, 0, sizeof(runtimeIcons));
	if (mutex_icons_uid >= 0)
		ksceKernelUnlockMutex(mutex_icons_uid, 1);
}

static void gui_drawRuntimeIcons(){
	if (mutex_icons_uid >= 0)
		ksceKernelLockMutex(mutex_icons_uid, 1, NULL);
	for (int i = 1; i < ICON_ID__NUM; i++){
		if (runtimeIcons[i].enabled)
			gui_drawIconAtFBMode((ICON_ID)i, runtimeIcons[i].x, runtimeIcons[i].y, runtimeIcons[i].colorMode);
	}
	if (mutex_icons_uid >= 0)
		ksceKernelUnlockMutex(mutex_icons_uid, 1);
}

bool isMenuAllowed(){
	for (int i = 0; i < SIZE(whitelistedMenus); i++)
		if (gui_menu->id == whitelistedMenus[i])
			return true;
	return false;
}

struct MenuEntry* gui_getEntry(){
	return &gui_menu->entries[gui_menu->idx % gui_menu->num];
}
void gui_generateBtnComboName(char* str, uint32_t btns, int max){
	int i = -1;
	int counter = 0;
	while (++i < HW_BUTTONS_NUM){
		if (btn_has(btns, HW_BUTTONS[i])) {
			if (counter >=  max){
				str[strlen(str) - 2] = '.';
				str[strlen(str) - 1] = '.';
				break;
			} else {
				counter++;
				strcat(str, STR_BTN_S[i]);
			}
		}
	}
}

//Calculate starting index for scroll menu
int gui_calcStartingIndex(int idx, int entriesNum, int screenEntries, int bottomOffset){
	int ret = max(0, idx - (screenEntries - bottomOffset - 1));
	while (ret > 0 && (entriesNum - ret) < screenEntries) ret--;
	return ret;
}
void gui_setColorHeader(uint8_t isCursor){
	if (isCursor){
		rendererv_setColor(theme[COLOR_CURSOR_HEADER]);
	} else {
		rendererv_setColor(theme[COLOR_HEADER]);
	}
}
void gui_setColor(uint8_t isCursor, uint8_t isDefault){
	if (isCursor){
		if (isDefault) rendererv_setColor(theme[COLOR_CURSOR_DEFAULT]);
		else rendererv_setColor(theme[COLOR_CURSOR_ACTIVE]);
	} else {
		if (isDefault) rendererv_setColor(theme[COLOR_DEFAULT]);
		else rendererv_setColor(theme[COLOR_ACTIVE]);
	}
}
void gui_setColorExt(uint8_t isCursor, uint8_t isDefault, uint8_t isDisabled){
	if (isCursor){
		if     (isDisabled) rendererv_setColor(theme[COLOR_CURSOR_DANGER]);
		else if (isDefault) rendererv_setColor(theme[COLOR_CURSOR_DEFAULT]);
		else                rendererv_setColor(theme[COLOR_CURSOR_ACTIVE]);
	} else {
		if     (isDisabled) rendererv_setColor(theme[COLOR_DANGER]);
		else if (isDefault) rendererv_setColor(theme[COLOR_DEFAULT]);
		else                rendererv_setColor(theme[COLOR_ACTIVE]);
	}
}
void gui_drawStringFRight(int x, int y, const char *format, ...){
	char str[512] = { 0 };
	va_list va;

	va_start(va, format);
	vsnprintf(str, 512, format, va);
	va_end(va);

	rendererv_drawString(UI_WIDTH - (cn_display_len(str) + 2) * CHA_W - x, y, str);
}
void gui_drawScroll(int8_t up, int8_t down){
	rendererv_setColor(theme[COLOR_HEADER]);
	if (up)
		rendererv_drawImage(UI_WIDTH - ICN_ARROW_X - 3, HEADER_HEIGHT + 3, ICN_ARROW_X, ICN_ARROW_Y, ICN_ARROW_UP);
	if (down)
		rendererv_drawImage(UI_WIDTH - ICN_ARROW_X - 3, UI_HEIGHT - HEADER_HEIGHT - ICN_ARROW_X - 3, ICN_ARROW_X, ICN_ARROW_Y, ICN_ARROW_DOWN);
}
void gui_drawFullScroll(int8_t up, int8_t down, float pos){
	if (!up && !down) return;
	rendererv_setColor(theme[COLOR_HEADER]);
	uint16_t calculatedPos = HEADER_HEIGHT + 4 + ICN_ARROW_Y + pos * (UI_HEIGHT - 2 * HEADER_HEIGHT - 2 * ICN_ARROW_Y - ICN_SLIDER_Y - 8);
	rendererv_drawImage(UI_WIDTH - ICN_ARROW_X - 3, calculatedPos, ICN_SLIDER_X, ICN_SLIDER_Y, ICN_SLIDER);
	gui_drawScroll(1,1);
}
void gui_drawEditPointer(uint16_t x, uint16_t y){
	rendererv_drawImage(x, y, ICN_ARROW_X, ICN_ARROW_Y, (ticker % 32 < 16) ? ICN_ARROW_LEFT : ICN_ARROW_RIGHT);
}
void drawHeader(){
	rendererv_drawRectangle(0, 0, UI_WIDTH, HEADER_HEIGHT - 1, theme[COLOR_BG_HEADER]);//BG
	rendererv_drawRectangle(0, HEADER_HEIGHT - 1, UI_WIDTH, 1, theme[isSafeBoot ? COLOR_ACTIVE : COLOR_HEADER]);//Separator
	rendererv_setColor(theme[isSafeBoot ? COLOR_ACTIVE : COLOR_HEADER]);
	if (gui_menu->onDrawHeader != NULL)
		gui_menu->onDrawHeader();
	else 
		rendererv_drawString(L_0, 3, gui_menu->name);
}
/* ===== 底部提示渲染 =====
 * 规则：
 *  1) 一屏能完整显示 -> 整行显示，不滚动；
 *  2) 超宽 -> 按“完整按键提示项”分页轮播（不切断任何按键提示项，切换不丢项）；
 *  3) 轮播时额外插入当前选中项的说明文字（MenuEntry.desc），与按键提示交替显示。 */
#define FOOTER_MAX_PAGES 12

typedef struct FooterSlice{
	int start;
	int end;
} FooterSlice;

/* 提示串归一化：连续空格压成 1 个，去掉首尾空格；$x 图标整对保留 */
static void footerNormalize(const char* src, char* dst, int cap){
	int out = 0, lastSpace = 0;
	for (int i = 0; src[i] != '\0' && out < cap - 3; i++){
		unsigned char c = (unsigned char)src[i];
		if (c == '$' && src[i + 1] != '\0'){
			dst[out++] = src[i];
			dst[out++] = src[i + 1];
			i++;
			lastSpace = 0;
			continue;
		}
		if (c == ' '){
			if (out == 0 || lastSpace) continue;
			dst[out++] = ' ';
			lastSpace = 1;
			continue;
		}
		dst[out++] = src[i];
		lastSpace = 0;
	}
	while (out > 0 && dst[out - 1] == ' ') out--;
	dst[out] = '\0';
}

/* 以“空格”为界把提示串打包成若干页，每页显示宽度不超过 STR_SIZE 格 */
static int footerSplit(const char* s, FooterSlice* pages, int maxPages){
	int n = (int)strlen(s);
	int i = 0, count = 0;
	int curStart = -1, curCells = 0;

	while (i < n){
		while (i < n && s[i] == ' ') i++;
		if (i >= n) break;

		int tokStart = i, tokCells = 0;
		while (i < n && s[i] != ' '){
			unsigned char c = (unsigned char)s[i];
			if (c == '$' && i + 1 < n){ tokCells += 2; i += 2; }			//$x 图标占 2 格
			else if (c >= 0xE0 && i + 2 < n){ tokCells += 1; i += 3; }	//UTF-8 汉字占 1 格
			else { tokCells += 1; i++; }
		}

		if (curStart < 0){
			curStart = tokStart;
			curCells = tokCells;
		} else if (curCells + 1 + tokCells > STR_SIZE){
			int e = tokStart;
			while (e > curStart && s[e - 1] == ' ') e--;
			if (count < maxPages){ pages[count].start = curStart; pages[count].end = e; count++; }
			curStart = tokStart;
			curCells = tokCells;
		} else {
			curCells += 1 + tokCells;
		}
	}
	if (curStart >= 0 && count < maxPages){
		int e = n;
		while (e > curStart && s[e - 1] == ' ') e--;
		pages[count].start = curStart;
		pages[count].end = e;
		count++;
	}
	return count;
}

/* 说明文字超宽时按格截断（不切断 UTF-8 字节） */
static const char* footerFitDesc(const char* desc){
	static char dbuf[160];
	if (cn_display_len(desc) <= STR_SIZE) return desc;

	int n = (int)strlen(desc), k = 0, out = 0, cells = 0;
	while (k < n){
		unsigned char c = (unsigned char)desc[k];
		int step = 1, cellsUsed = 1;
		if (c == '$' && k + 1 < n){ step = 2; cellsUsed = 2; }
		else if (c >= 0xE0 && k + 2 < n){ step = 3; }
		if (cells + cellsUsed > STR_SIZE) break;
		if (out + step >= (int)sizeof(dbuf)) break;
		memcpy(&dbuf[out], &desc[k], step);
		out += step;
		k += step;
		cells += cellsUsed;
	}
	dbuf[out] = '\0';
	return dbuf;
}

void drawFooter(){
	rendererv_drawRectangle(0, UI_HEIGHT - (HEADER_HEIGHT - 1), UI_WIDTH, HEADER_HEIGHT - 1, theme[COLOR_BG_HEADER]);//BG
	rendererv_drawRectangle(0, UI_HEIGHT - HEADER_HEIGHT, UI_WIDTH, 1, theme[isSafeBoot ? COLOR_ACTIVE : COLOR_HEADER]);//Separator
	if (!gui_menu->footer) return;

	/* 页脚提示文案按“圆圈确认”撰写；若当前为叉键确认，则互换 $X/$C 图标 */
	char fbuf[256];
	const char* fstr = gui_menu->footer;
	if (!gui_isCircleConfirm()){
		size_t fl = strlen(fstr);
		if (fl > sizeof(fbuf) - 1) fl = sizeof(fbuf) - 1;
		memcpy(fbuf, fstr, fl);
		fbuf[fl] = '\0';
		for (size_t p = 0; p + 1 < fl; p++){
			if (fbuf[p] == '$'){
				if (fbuf[p + 1] == 'X') fbuf[p + 1] = 'C';
				else if (fbuf[p + 1] == 'C') fbuf[p + 1] = 'X';
				p++;
			}
		}
		fstr = fbuf;
	}

	/* 光标/菜单变化时重置轮播计时，避免说明页延迟出现 */
	static enum MENU_ID lastMenu = MENU_ID__NUM;
	static int lastIdx = -1;
	if (gui_menu->id != lastMenu || (int)gui_menu->idx != lastIdx){
		lastMenu = gui_menu->id;
		lastIdx = (int)gui_menu->idx;
		tickFooter = ksceKernelGetSystemTimeWide();
	}

	rendererv_setColor(theme[isSafeBoot ? COLOR_ACTIVE : COLOR_HEADER]);
	int y = UI_HEIGHT - HEADER_HEIGHT + 4;

	FooterSlice pages[FOOTER_MAX_PAGES];
	/* 归一化：把原串里大量对齐空格压成单个，避免“返回/关闭”被推到屏外 */
	char nbuf[256];
	footerNormalize(fstr, nbuf, sizeof(nbuf));
	int numPages = footerSplit(nbuf, pages, FOOTER_MAX_PAGES);
	if (numPages < 1) return;

	const char* desc = NULL;
	if (gui_menu->entries != NULL && gui_menu->idx < gui_menu->num){
		MenuEntry* me = &gui_menu->entries[gui_menu->idx];
		if (me->descBuf != NULL && me->descBuf[0] != '\0') desc = me->descBuf;
		else desc = me->desc;
	}
	bool hasDesc = (desc != NULL && desc[0] != '\0');
	if (hasDesc) desc = footerFitDesc(desc);

	int slots = numPages + (hasDesc ? 1 : 0);
	if (slots <= 1){
		rendererv_drawString(L_0, y, nbuf);
		return;
	}

	/* 时间轴：按键提示页各占 DELAY_FOOTER，说明页占 DELAY_FOOTER_DESC */
	int64_t now = ksceKernelGetSystemTimeWide();
	int64_t t = now - tickFooter;
	int64_t period = (int64_t)numPages * DELAY_FOOTER + (hasDesc ? DELAY_FOOTER_DESC : 0);
	if (period <= 0) period = DELAY_FOOTER;
	t %= period;
	if (t < 0) t = 0;
	int slot = 0;
	int64_t acc = 0;
	for (int i = 0; i < slots; i++){
		acc += (i < numPages) ? (int64_t)DELAY_FOOTER : (int64_t)DELAY_FOOTER_DESC;
		if (t < acc){ slot = i; break; }
	}

	if (hasDesc && slot >= numPages){
		rendererv_drawString(L_0, y, desc);
		return;
	}

	FooterSlice* pg = &pages[slot];
	char sub[128];
	int len = pg->end - pg->start;
	if (len <= 0) return;
	if (len > (int)sizeof(sub) - 1) len = (int)sizeof(sub) - 1;
	memcpy(sub, nbuf + pg->start, len);
	sub[len] = '\0';
	rendererv_drawString(L_0, y, sub);
}

void drawIndent(){
	int y = (gui_menu->idx - gui_calcStartingIndex(gui_menu->idx, gui_menu->num, gui_lines, BOTTOM_OFFSET)) * CHA_H
		+ HEADER_HEIGHT + CHA_H / 2;
	rendererv_drawRectangle(L_1 - 5, y - 1, UI_WIDTH - 2 * L_1 + 4, CHA_H + 2, theme[COLOR_BG_HEADER]);//BG
	rendererv_setColor(theme[COLOR_HEADER]);   
}

void gui_drawTouchPointer(uint32_t panel, TouchPoint* tp){
	gui_drawTouchPointerN(panel, tp, NULL);
}

void gui_drawTouchPointerN(uint32_t panel, TouchPoint* tp, char* str){
	TouchPoints2 size = T_SIZE[panel];
	int x = (float)fbWidth / (size.b.x - size.a.x) * (tp->x - size.a.x);
	int y = (float)fbHeight / (size.b.y - size.a.y) * (tp->y - size.a.y);
	renderer_setColor(theme[COLOR_TOUCH_SHADOW]);
	renderer_drawImage(x - 10, y - 4, ICN_TOUCH_X, ICN_TOUCH_Y, ICN_TOUCH);
	renderer_setColor(panel ? theme[COLOR_TOUCH_BOTTOM] : theme[COLOR_TOUCH_FRONT]);
	renderer_drawImage(x - 11, y - 5, ICN_TOUCH_X, ICN_TOUCH_Y, ICN_TOUCH);
	if (str != NULL){
		renderer_setColor(theme[COLOR_TOUCH_SHADOW]);
		renderer_drawString(x + 19, y + 10, str);
		renderer_setColor(panel ? theme[COLOR_TOUCH_BOTTOM] : theme[COLOR_TOUCH_FRONT]);
		renderer_drawString(x + 18, y + 9, str);
	}
}

void drawEmulatedPointersForPanel(uint32_t panel){
	for (int i = 0; i < et[panel].num; i++){
		if (et[panel].reports[i].isSwipe){
			if (profile.entries[PR_TO_DRAW_SWIPE].v.b)
				gui_drawTouchPointer(panel, &et[panel].reports[i].swipeCurrentPoint);
		} else if (et[panel].reports[i].isSmartSwipe){
			if (profile.entries[PR_TO_DRAW_SMART_SWIPE].v.b)
				gui_drawTouchPointer(panel, &et[panel].reports[i].swipeEndPoint);
		} else {
			if (profile.entries[PR_TO_DRAW_POINT].v.b)
				gui_drawTouchPointer(panel, &et[panel].reports[i].point);
		}
	}
	if (profile.entries[PR_TO_DRAW_NATIVE].v.b && !isPSTVTouchEmulation){
		for (int i = 0; i < td[panel].reportNum; i++){
			TouchPoint tp = (TouchPoint){
				x: td[panel].report[i].x, 
				y: td[panel].report[i].y};
			gui_drawTouchPointer(panel, &tp);
		}
	}
}

void drawBody() {
	rendererv_drawRectangle(0, HEADER_HEIGHT, UI_WIDTH, UI_HEIGHT -  2 * HEADER_HEIGHT, theme[COLOR_BG_BODY]);
	if (!gui_menu->noIndent)
		drawIndent();

	//Draw menu
	uint32_t menuY = HEADER_HEIGHT - CHA_H / 2;
	gui_lines = ((float)(UI_HEIGHT - 2 * HEADER_HEIGHT)) / CHA_H - 1;
    
    if (gui_menu->onDraw)
        gui_menu->onDraw(menuY);
    else
        onDraw_generic(menuY);
}

// 圆角半径与逐行内缩表（半径 8 像素，1/4 圆弧近似）
#define POPUP_CORNER_R 8
static const uint8_t popupCornerInset[POPUP_CORNER_R] = {5, 3, 2, 1, 1, 0, 0, 0};

static void drawPopupRoundedRect(uint32_t x, uint32_t y, uint32_t w, uint32_t h){
	uint32_t r = POPUP_CORNER_R;
	if (w <= 2 * r || h <= 2 * r){
		renderer_drawRectangle(x, y, w, h);
		return;
	}
	renderer_drawRectangle(x, y + r, w, h - 2 * r);
	for (uint32_t i = 0; i < r; i++){
		uint32_t inset = popupCornerInset[i];
		if (inset * 2 >= w)
			inset = 0;
		renderer_drawRectangle(x + inset, y + i, w - 2 * inset, 1);
		renderer_drawRectangle(x + inset, y + h - 1 - i, w - 2 * inset, 1);
	}
}

void drawBlankPopup(){
	renderer_setColor(BLACK);
	drawPopupRoundedRect(
		CHA_W, CHA_H, 
		CHA_W * (max(cn_display_len(popupHeader), cn_display_len(popupMessage)) + 1), CHA_H * 3);
}

void drawPopup(){
	if (!settings[POP_ALL].v.b)
		return;
	renderer_setColor(theme[COLOR_BG_HEADER]);
	drawPopupRoundedRect(
		CHA_W, CHA_H, 
		CHA_W * (max(cn_display_len(popupHeader), cn_display_len(popupMessage)) + 2), CHA_H * 3 + 1);
	renderer_setColor(popupColor);
	renderer_drawStringF(CHA_W * 1.5, CHA_H * 1.5 - 1, popupHeader);
	renderer_setColor(theme[COLOR_DEFAULT]);
	renderer_drawStringF(CHA_W * 1.5, CHA_H * 2.5 + 3, popupMessage);
}

void updatePopup(){
	if (!isPopupActive)
		return;

	if (popupTTL != 0 && (ksceKernelGetSystemTimeWide() > popupTTL + popupTick)){
		isPopupActive = false;
		drawBlankPopup();
		return;
	}

	drawPopup();
}

void popupShow(char* header, char* message, uint ttl, uint32_t clr){
	strclone(popupHeader, header);
	strclone(popupMessage, message);
	popupTTL = ttl;
	popupTick = ksceKernelGetSystemTimeWide();
	popupColor = clr;
	isPopupActive = true;
}

static char gui_titleNameBuf[40];
char* gui_titleName(const char* tid){
	if (!tid || !tid[0])
		snprintf(gui_titleNameBuf, sizeof(gui_titleNameBuf), "主界面");
	else if (streq(tid, HOME) || streq(tid, "main") || streq(tid, "HOME_"))
		snprintf(gui_titleNameBuf, sizeof(gui_titleNameBuf), "主界面");
	else if (streq(tid, "GLOBAL") || streq(tid, "global"))
		snprintf(gui_titleNameBuf, sizeof(gui_titleNameBuf), "全局默认");
	else
		snprintf(gui_titleNameBuf, sizeof(gui_titleNameBuf), "%s", tid);
	return gui_titleNameBuf;
}

void gui_popupShow(char* header, char* message, uint ttl){
	popupShow(header, message, ttl, theme[COLOR_HEADER]);
}
void gui_popupShowSuccess(char* header, char* message, uint ttl){
	popupShow(header, message, ttl, theme[COLOR_SUCCESS]);
}
void gui_popupShowWarning(char* header, char* message, uint ttl){
	popupShow(header, message, ttl, theme[COLOR_ACTIVE]);
}
void gui_popupShowDanger(char* header, char* message, uint ttl){
	popupShow(header, message, ttl, theme[COLOR_DANGER]);
}

void gui_popupHide(){
	isPopupActive = false;
}

void gui_draw(const SceDisplayFrameBuf *pParam){
	ksceKernelLockMutex(mutex_gui_uid, 1, NULL);
	ticker++;
	if (gui_isOpen) {
		renderer_setFB(pParam);
		drawHeader();
		drawBody();
		drawFooter();
		renderer_writeFromVFB(tickUIOpen, settings[SETT_ANIMATION].v.b);
		if (gui_menu->onDrawFB != NULL)
			gui_menu->onDrawFB();
	} else {
		renderer_setFB(pParam);
		if (gui_isBlankFrame){
			renderer_blankFrame();
			gui_isBlankFrame = false;
		}
		drawEmulatedPointersForPanel(SCE_TOUCH_PORT_FRONT);
		drawEmulatedPointersForPanel(SCE_TOUCH_PORT_BACK);
		gui_drawRuntimeIcons();
	}
	updatePopup();
    ksceKernelUnlockMutex(mutex_gui_uid, 1);
}

void gui_updateEmulatedTouch(SceTouchPortType panel, EmulatedTouch etouch, SceTouchData pData){
	et[panel] = etouch;
	td[panel] = pData;
}

/* 判断当前是否为“圆圈确认”
 * 依据：配置 > 兼容性 > 确定/取消键 (PR_MO_MAIN_BUTTON)
 *   0 = $C/$X 圆圈确认；1 = $X/$C 叉键确认；2 = 系统默认（读注册表 button_assign，0=圆圈确认）
 * 结果缓存，避免每帧读注册表。 */
int gui_isCircleConfirm(){
	static uint32_t cachedSetting = 0xFFFFFFFF;
	static int64_t cachedTick = 0;
	static bool cachedCircle = false;

	uint32_t setting = profile.entries[PR_MO_MAIN_BUTTON].v.u;
	int64_t tick = ksceKernelGetSystemTimeWide();
	if (setting != cachedSetting || tick - cachedTick > 500000){
		cachedSetting = setting;
		cachedTick = tick;
		if (setting == 0)
			cachedCircle = true;
		else if (setting == 1)
			cachedCircle = false;
		else {
			static char cat[] = "/CONFIG/SYSTEM";
			static char keyname[] = "button_assign";
			int assign = 1;
			ksceRegMgrGetKeyInt(cat, keyname, &assign);
			cachedCircle = (assign == 0);
		}
	}
	return cachedCircle;
}

void gui_input(SceCtrlData *ctrl) {
	if (tickUIOpen + TIME_MUTE_KEYS > ksceKernelGetSystemTimeWide())
		btn_del(&ctrl->buttons, hotkeys[HOTKEY_MENU].v.u);
	/* 中文版键位：按“确定/取消键”设置交换 叉/圈 语义，设置项被改动时立即生效 */
	if (gui_isCircleConfirm()){
		if (ctrl->buttons & SCE_CTRL_CROSS){ ctrl->buttons &= ~SCE_CTRL_CROSS; ctrl->buttons |= SCE_CTRL_CIRCLE; }
		else if (ctrl->buttons & SCE_CTRL_CIRCLE){ ctrl->buttons &= ~SCE_CTRL_CIRCLE; ctrl->buttons |= SCE_CTRL_CROSS; }
	}
		// return; // Menu trigger hotkey should not trigger any menu actions on menu open
	
	ksceKernelLockMutex(mutex_gui_uid, 1, NULL);
	
	if (gui_menu->onInput)
		gui_menu->onInput(ctrl);

	int64_t tick = ksceKernelGetSystemTimeWide();
	for (int i = 0; i < HW_BUTTONS_NUM; i++){
		if (btn_has(ctrl->buttons, HW_BUTTONS[i])){
			if (btns[i].isPressed){
				if (btns[i].isLongPressed){
					if (tick > btns[i].tickLastRepeat + DELAY_REPEAT){
						btns[i].tickLastRepeat = tick;
						//OnLongPress event
						if (gui_menu->onButton)
							gui_menu->onButton(HW_BUTTONS[i]);
						else 
							onButton_generic(HW_BUTTONS[i]);
					}
				} else {
					if (tick > btns[i].tickOnPress + DELAY_LONGPRESS){
						btns[i].isLongPressed = true;
						btns[i].tickLastRepeat = btns[i].tickOnPress;
						//OnLongPressStart event
					}
				}
			} else {
				btns[i].isPressed = true;
				btns[i].tickOnPress = tick;
				//OnPress event
				if (gui_menu->onButton)
					gui_menu->onButton(HW_BUTTONS[i]);
				else 
					onButton_generic(HW_BUTTONS[i]);
			}
		} else {
			// if (btns[i].isPressed){
				//OnRelease event
			// }
			btns[i].isPressed = false;
			btns[i].isLongPressed = false;
		}
	}
    ksceKernelUnlockMutex(mutex_gui_uid, 1);
}

void ui_fixIdx(Menu* m, int idx){
	if (m->entries == NULL) return;
	for (int i = 0; i < m->num; i++)
		if(m->entries[(idx + i) % m->num].type != HEADER_TYPE){
			m->idx = (idx + i) % m->num;
			break;
		}
}

void gui_registerMenu(Menu* m){
	menus[m->id] = m;
	ui_fixIdx(m, 0);
}

void gui_setIdx(int idx){
	if (idx < 0 || idx >= gui_menu->num){
		gui_setIdx(0);
		return;
	}
	gui_menu->idx = idx;
	ui_fixIdx(gui_menu, idx);
}

void open(enum MENU_ID id){
	if (menus[id]->onBuild)
		menus[id]->onBuild(menus[id]);
	gui_menu = menus[id];
	gui_setIdx(gui_menu->idx);
	tickMenuOpen = ksceKernelGetSystemTimeWide();
}
void gui_openMenu(enum MENU_ID id){
	menus[id]->prev = gui_menu->id;
	open(id);
}
void gui_openMenuSmart(enum MENU_ID id, enum MENU_ID prevId, enum MENU_ID nextId){
	menus[id]->next = nextId;
	menus[id]->prev = prevId;
	open(id);
}
void gui_openMenuSmartU(enum MENU_ID id, enum MENU_ID prevId, enum MENU_ID nextId, uint32_t dataUint){
	menus[id]->dataUint = dataUint;
	gui_openMenuSmart(id, prevId, nextId);
}
void gui_openMenuSmartI(enum MENU_ID id, enum MENU_ID prevId, enum MENU_ID nextId, int32_t dataInt){
	menus[id]->dataInt = dataInt;
	gui_openMenuSmart(id, prevId, nextId);
}
void gui_openMenuSmartPtr(enum MENU_ID id, enum MENU_ID prevId, enum MENU_ID nextId, void* dataPtr){
	menus[id]->dataPtr = dataPtr;
	gui_openMenuSmart(id, prevId, nextId);
}
void gui_openMenuPrev(){
	open(gui_menu->prev);
}
void gui_openMenuNext(){
	open(gui_menu->next);
}
void gui_openMenuParent(){
	open(gui_menu->parent);
}
void gui_nextEntry(){
	if (gui_menu->id == MENU_CREDITS_ID || gui_menu->id == MENU_HOKS_ID)
		gui_setIdx(min(gui_menu->idx + 1, gui_menu->num - gui_lines));
	else 
		gui_setIdx((gui_menu->idx + 1) % gui_menu->num);
}
void gui_prevEntry(){
	if (gui_menu->id == MENU_CREDITS_ID || gui_menu->id == MENU_HOKS_ID){
		gui_setIdx(max(0, gui_menu->idx - 1));
	} else {
		int idx = (gui_menu->num + gui_menu->idx - 1) % gui_menu->num;
		gui_menu->idx = idx;
		for (int i = 0; i < gui_menu->num; i++) //Search for prev non-header
			if(gui_menu->entries[(gui_menu->num + idx - i) % gui_menu->num].type != HEADER_TYPE){
				gui_menu->idx = (gui_menu->num + idx - i) % gui_menu->num;
				break;
			}
	}
}

void gui_open(const SceDisplayFrameBuf *pParam){
	if (rendererv_allocVirtualFB() < 0){
		LOG("memory allocation for menu failed\n");
		gui_popupShowDanger("错误", "内存不足", TTL_POPUP_LONG);
		return;
	}
	ksceKernelLockMutex(mutex_gui_uid, 1, NULL);
	gui_setIdx(0);
	gui_isOpen = true;
	tickUIOpen = tickMenuOpen = ksceKernelGetSystemTimeWide();
	LOG("gui_open() tickUIOpen=%lli\n", tickUIOpen);
    ksceKernelUnlockMutex(mutex_gui_uid, 1);
}
void gui_close(){
	ksceKernelLockMutex(mutex_gui_uid, 1, NULL);
	rendererv_freeVirtualFB();
	gui_isOpen = false;
	tickUIClose = ksceKernelGetSystemTimeWide();
	profile.version = ksceKernelGetSystemTimeWide();
	sync();
	LOGF("gui_close()\n");
	gui_isBlankFrame = (profile.entries[PR_MO_BLANK_FRAME].v.b);
	if (!isMenuAllowed())
		gui_menu = menus[MENU_MAIN_ID];
    ksceKernelUnlockMutex(mutex_gui_uid, 1);
	
	// Autosave
	if (settings[SETT_AUTOSAVE].v.b){
		if (isSafeBoot){
			gui_popupShowWarning("$! 安全模式", "配置自动保存已禁用", TTL_POPUP_SHORT);
		} else {

			char profile_to_save[64];
			sprintf(profile_to_save, isSecondaryProfileLoaded ? "%s%s" : "%s", titleid, SECONDARY_PROFILE_SUFFIX);
			
			profile_save(profile_to_save);
			if (settings[POP_SAVE].v.b) {
				char pop_message[64];
				sprintf(pop_message, isSecondaryProfileLoaded ? "%s（副）" : "%s", gui_titleName(titleid));
				gui_popupShowSuccess("$G 配置已保存", pop_message, TTL_POPUP_SHORT);
			}
		}
	}
}

void gui_init(){
	memset(&btns, 0, sizeof(btns));
	gui_iconRemoveAll();
    mutex_gui_uid = ksceKernelCreateMutex("reVita_mutex_gui", 0, 0, NULL);
	mutex_icons_uid = ksceKernelCreateMutex("reVita_mutex_icons", 0, 0, NULL);
	gui_menu = menus[MENU_MAIN_ID]; //&menu_main;

    renderer_init();
    rendererv_init(UI_WIDTH, UI_HEIGHT);

	menu_initMain();
	menu_initAnalog();
	menu_initTouch();
	menu_initTurbo();
	menu_initGyro();
	menu_initController();
	menu_initMore();
	menu_initSettings();
	menu_initHotkeys();

	menu_initCredits();
	menu_initProfile();
	menu_initSavemanager();

	menu_initDebugHooks();
	menu_initDebugButtons();

	menu_initPickButton();
	menu_initPickAnalog();
	menu_initPickTouch();
	menu_initRemap();

	gui_menu = menus[MENU_MAIN_ID];
	gui_setIdx(0);
}
void gui_destroy(){
	renderer_destroy();
    if (mutex_icons_uid >= 0)
        ksceKernelDeleteMutex(mutex_icons_uid);
    if (mutex_gui_uid >= 0)
        ksceKernelDeleteMutex(mutex_gui_uid);
}
