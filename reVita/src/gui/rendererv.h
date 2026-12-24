#ifndef _RENDERERV_H_
#define _RENDERERV_H_

#include <stdbool.h>
#include <string.h>

#define CHA_W  12		//Character size in pexels
#define CHA_H  20

/* 按实际显示格数统计宽度：UTF-8 汉字串与 "$x" 图标各算 1 格 */
static inline int cn_display_len(const char* s){
	if (s == NULL) return 0;
	size_t n = strlen(s);
	int cells = 0;
	for (size_t i = 0; i < n; i++){
		unsigned char c = (unsigned char)s[i];
		if (c == '$' && i + 1 < n){ i++; cells += 2; }
		else if (c >= 0xE0 && i + 2 < n){ i += 2; cells++; }
		else cells++;
	}
	return cells;
}

extern uint32_t* vfb_base;
extern uint32_t uiWidth, uiHeight;

void rendererv_drawChar(char character, int x, int y);
void rendererv_drawCharIcon(uint32_t character, int x, int y);
void rendererv_drawImage(uint32_t x, uint32_t y, uint32_t w, uint32_t h, const unsigned char* img);
void rendererv_drawString(int x, int y, const char *str);
void rendererv_drawStringF(int x, int y, const char *format, ...);
void rendererv_drawRectangle(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t clr);

void rendererv_setColor(uint32_t clr);
void rendererv_setStripped(bool flag);

int rendererv_allocVirtualFB();
int rendererv_freeVirtualFB();

void rendererv_init(uint32_t w, uint32_t h);
void rendererv_destroy();

#endif