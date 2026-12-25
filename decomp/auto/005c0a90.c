#include "../decomp.h"

/* schedules a step/rate for a stream object: stores a count at +0x10 and a per-step delta at +0x14, or calls Sfx_StopEntry if the volume is at or below -5000 */
GAME_FN(0x5c0a90, CDECLCALL, uint8_t, Sfx_StartFade, (int32_t *pp, int32_t *pn)) {
    uint32_t obj = (uint32_t)*pp;
    int32_t n = *pn;
    if (obj == 0) {
        return 0;
    }
    uint32_t inner = FIELD(uint32_t, obj, 4);
    uint32_t vt = FIELD(uint32_t, inner, 0);
    uint8_t ok = (uint8_t)CALL_THIS(FIELD(uint32_t, vt, 0x1c), inner);
    if (ok != 0) {
        uint32_t cur = FIELD(uint32_t, obj, 0x10);
        if (cur == 0 || !(cur < (uint32_t)n + 1u)) {
            if (n < 5) {
                n = 5;
            }
            inner = FIELD(uint32_t, obj, 4);
            vt = FIELD(uint32_t, inner, 0);
            int32_t v = (int32_t)CALL_THIS(FIELD(uint32_t, vt, 0x38), inner);
            if (v > -5000) {
                FIELD(uint32_t, obj, 0x10) = (uint32_t)(n + 1);
                FIELD(int32_t, obj, 0x14) = (int32_t)(-5000 - v) / n;
                return 1;
            }
            uint32_t local = obj;
            CALL(Sfx_StopEntry, &local);
        }
    }
    return 1;
}
