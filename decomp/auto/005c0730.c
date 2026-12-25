#include "../decomp.h"

/* picks a free 0x18-byte slot entry for the given id, then starts its object (virtual calls +0x34 / +0xc / +0x34) with a volume scaled by /127 */
GAME_FN(0x5c0730, CDECLCALL, uint32_t, Sfx_Play, (uint32_t param_1)) {
    uint32_t p = param_1;
    int32_t idx = (int32_t)CALL(Sfx_GetIndex, p);
    uint32_t best = 0;
    if (idx < 0) return 0;
    uint32_t base = Sfx_Entries + (uint32_t)idx * 0x18;
    uint32_t cur;
    uint8_t flag;
    int32_t i;
    for (i = 0, cur = base; i < 1; i++, cur += 0x18) {
        if (FIELD(uint32_t, cur, 0xc) != 0) return 0;
    }
    flag = 0;
    cur = base;
    for (i = 0; i < 1; i++, cur += 0x18) {
        void **obj = FIELD(void **, cur, 4);
        uint8_t r = (uint8_t)CALL_THIS(((uint32_t *)*obj)[7], obj);
        if (r == 0) {
            best = cur;
            flag = 1;
            goto done;
        }
        uint32_t st = FIELD(uint32_t, cur, 0x10);
        if (st == 0 || st > 5) {
            if (best != 0) {
                int32_t a = (int32_t)CALL(Sound_GetPlayPosition, FIELD(void *, cur, 4));
                if (a == -1) return 0;
                int32_t b = (int32_t)CALL(Sound_GetPlayPosition, FIELD(void *, best, 4));
                if (a >= b) continue;
            }
            best = cur;
        }
    }
done:
    if (flag != 0) {
        p = base;
        CALL(Sfx_FadeOutEntry, (uint32_t)&p, ADDR(Sfx_CutFadeFrames));
    } else {
        p = base;
        CALL(Sfx_StopEntry, (uint32_t)&p);
    }
    void **obj = FIELD(void **, best, 4);
    if (obj == NULL) return 0;
    if (FIELD(uint32_t, best, 0xc) != 0) return 0;
    FIELD(uint32_t, best, 0xc) = 5;
    FIELD(uint32_t, best, 0x10) = 0;
    {
        uint32_t *vt = (uint32_t *)*obj;
        p = (uint32_t)(((int32_t)Sfx_Volume * GAME_VAR(int32_t, ADDR(Sfx_TableVolumes) + (uint32_t)idx * 16)) / 0x7f);
        uint32_t v = CALL(Audio_VolumeToDecibels, (uint32_t)&p);
        if (CALL_THIS(vt[0x34 / 4], obj, v) != 0) return 0;
    }
    {
        uint32_t *vt = (uint32_t *)*obj;
        if (CALL_THIS(vt[0xc / 4], obj) != 0) return 0;
    }
    {
        uint32_t *vt = (uint32_t *)*obj;
        p = (uint32_t)(((int32_t)Sfx_Volume * GAME_VAR(int32_t, ADDR(Sfx_TableVolumes) + (uint32_t)idx * 16)) / 0x7f);
        uint32_t v = CALL(Audio_VolumeToDecibels, (uint32_t)&p);
        uint32_t r = CALL_THIS(vt[0x34 / 4], obj, v);
        return r != 0 ? 0 : best;
    }
}
