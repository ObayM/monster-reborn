#include "../decomp.h"

/* Fades the sub-object at +8 over 25 timer ticks, probes it at -10000, restores the level, clears flags +0x34/+0x35 and returns the probe result's low byte */
GAME_FN(0x494c10, THISCALL, uint32_t, MusicPlayer_FadeOutAndStop, (void *self)) {
    uint32_t *timer = (uint32_t *)&ORIG_STACK(uint32_t, 0x10);
    uint32_t base, step, i;
    uint32_t res;
    void **obj;

    base = CALL_THIS(((uint32_t *)*(void **)self)[0x38 / 4], self);
    step = (uint32_t)((int32_t)(base + 10000u) / 25);
    CALL(Timer_Construct, timer);
    CALL(Timer_Reset, timer);
    i = 0;
    do {
        obj = FIELD(void **, self, 8);
        CALL_THIS(((uint32_t *)*obj)[0x20 / 4], obj, base - i * step);
        i = CALL(Timer_GetElapsed, timer);
    } while ((int32_t)i < 0x19);
    obj = FIELD(void **, self, 8);
    CALL_THIS(((uint32_t *)*obj)[0x20 / 4], obj, 0xffffd8f0u);
    obj = FIELD(void **, self, 8);
    res = CALL_THIS(((uint32_t *)*obj)[0x8 / 4], obj, 0) & 0xffu;
    obj = FIELD(void **, self, 8);
    CALL_THIS(((uint32_t *)*obj)[0x20 / 4], obj, base);
    FIELD(uint8_t, self, 0x34) = 0;
    FIELD(uint8_t, self, 0x35) = 0;
    obj = FIELD(void **, self, 8);
    CALL_THIS(((uint32_t *)*obj)[0x3c / 4], obj, 0);
    CALL(Timer_Destroy, timer);
    return res;
}
