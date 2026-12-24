#ifndef _REMAPSV_H_
#define _REMAPSV_H_

#include "fio/profile.h"

/* The original export uses the pre-compound-rule Profile layout. */
#define REVITA_LEGACY_PROF_NUM 40

typedef struct ReVitaLegacyRemapRuleParam{
	TouchPoint tPoint;
	TouchPoints2 tPoints;
	uint32_t btn;
}ReVitaLegacyRemapRuleParam;

typedef struct ReVitaLegacyRemapAction{
	int32_t type;
	int32_t action;
	ReVitaLegacyRemapRuleParam param;
}ReVitaLegacyRemapAction;

typedef struct ReVitaLegacyRemapRule{
	ReVitaLegacyRemapAction trigger;
	ReVitaLegacyRemapAction emu;
	bool propagate;
	int32_t turbo;
	bool sticky;
	bool disabled;
}ReVitaLegacyRemapRule;

typedef struct ReVitaLegacyProfile{
	char titleid[32];
	int32_t version;
	uint8_t remapsNum;
	ReVitaLegacyRemapRule remaps[REMAP_NUM];
	ProfileEntry entries[REVITA_LEGACY_PROF_NUM];
}ReVitaLegacyProfile;

/*export*/ extern void reVita_getProfile(void* p);
/*export*/ extern void reVita_getProfileV2(Profile* p, uint32_t size);
/*export*/ extern int reVita_setSceMotionState(SceMotionState *pData, int r);

#endif
