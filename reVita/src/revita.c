#include <vitasdkkern.h>
#include <psp2/motion.h>
#include <stdbool.h>
#include <string.h>
#include "fio/profile.h"
#include "export.h"
#include "revita.h"
#include "log.h"

#define TTL   500##000
static SceUID mutex_sce_ms_uid = -1;

//Arguments for sceMotionGetState
SceInt64 tick = 0;
SceMotionState sms;
int result; 
bool reset = false;

static int32_t legacyActionType(enum REMAP_ACTION_TYPE type){
	if (type >= REMAP_TYPE_ICON_ACTIONS)
		return REMAP_TYPE_DISABLED - 1;
	return type;
}

static int32_t legacyAction(enum REMAP_ACTION action){
	if (action >= REMAP_ICON_DRAW)
		return REMAP_ANALOG_UP;
	return action;
}

static void copyLegacyAction(ReVitaLegacyRemapAction* dst, RemapAction* src){
	dst->type = legacyActionType(src->type);
	dst->action = legacyAction(src->action);
	dst->param.tPoint = src->param.tPoint;
	dst->param.tPoints = src->param.tPoints;
	dst->param.btn = src->param.btn;
}

static void makeLegacyProfile(ReVitaLegacyProfile* dst){
	memset(dst, 0, sizeof(*dst));
	memcpy(dst->titleid, profile.titleid, sizeof(dst->titleid));
	dst->version = profile.version;
	dst->remapsNum = profile.remapsNum > REMAP_NUM ? REMAP_NUM : profile.remapsNum;
	for (int i = 0; i < dst->remapsNum; i++){
		struct RemapRule* src = &profile.remaps[i];
		ReVitaLegacyRemapRule* rule = &dst->remaps[i];
		copyLegacyAction(&rule->trigger, &src->trigger);
		copyLegacyAction(&rule->emu, &src->emu);
		rule->propagate = src->propagate;
		rule->turbo = src->turbo;
		rule->sticky = src->sticky;
		rule->disabled = src->disabled;
	}
	for (int i = 0; i < REVITA_LEGACY_PROF_NUM; i++){
		int currentId = i >= PR_TO_SWIPE_SMART_SENS - 1 ? i + 1 : i;
		dst->entries[i] = profile.entries[currentId];
		dst->entries[i].id = i;
	}
}

/*export*/ void reVita_getProfile(void* p){
    ReVitaLegacyProfile legacy;
	makeLegacyProfile(&legacy);
    ksceKernelMemcpyKernelToUser((uintptr_t)p, &legacy, sizeof(legacy));
}

/*export*/ void reVita_getProfileV2(Profile* p, uint32_t size){
	if (size > sizeof(profile))
		size = sizeof(profile);
	if (size > 0)
		ksceKernelMemcpyKernelToUser((uintptr_t)p, &profile, size);
}

/*export*/ int reVita_setSceMotionState(SceMotionState *pData, int r){
    ksceKernelLockMutex(mutex_sce_ms_uid, 1, NULL);

    ksceKernelMemcpyUserToKernel(&sms, (uintptr_t)pData, sizeof(SceMotionState)); 
    result = r;
    tick = ksceKernelGetSystemTimeWide();
    int ret = reset;
    if (reset)
        reset = false;

    ksceKernelUnlockMutex(mutex_sce_ms_uid, 1);

    return ret;

}

int revita_sceMotionGetState(SceMotionState *pData){
    int ret = -1;
    ksceKernelLockMutex(mutex_sce_ms_uid, 1, NULL);

    if (tick + TTL > ksceKernelGetSystemTimeWide()){
        memcpy(pData, &sms, sizeof(SceMotionState));
        ret = result;
    }
    
    ksceKernelUnlockMutex(mutex_sce_ms_uid, 1);
    return ret;
}

void revita_sceMotionReset(){
    ksceKernelLockMutex(mutex_sce_ms_uid, 1, NULL);
    reset = true;
    ksceKernelUnlockMutex(mutex_sce_ms_uid, 1);
}

void revita_init(){
    mutex_sce_ms_uid = ksceKernelCreateMutex("reVita_mutex_userspace", 0, 0, NULL);
}
void revita_destroy(){
    if (mutex_sce_ms_uid >= 0)
        ksceKernelDeleteMutex(mutex_sce_ms_uid);
}
