#include "../decomp.h"

/* out-parameter struct filled by the slot query helpers */
typedef struct SlotInfo SlotInfo;
struct SlotInfo {
    uint32_t f0; /* 0x00 */
    int32_t f1;  /* 0x04 */
    int32_t f2;  /* 0x08 */
};
_Static_assert(sizeof(SlotInfo) == 12, "SlotInfo");

/* scan 5 entries of the param_2-parity table and return the index with the best clamped field */
GAME_FN(0x5b0090, CDECLCALL, int32_t, Slot_PickBest_5b0090, (uint32_t param_1, uint32_t param_2, int32_t param_3, int32_t param_4, int32_t param_5)) {
    int32_t bestIdx = -1;
    int32_t bestScore = -1;
    uint32_t tableBase = 0xa55d74u + (param_2 & 1u) * 0xd44u;
    int32_t i;
    for (i = 0; i < 5; i++) {
        uint32_t slot = *(uint32_t *)(uintptr_t)(tableBase + (uint32_t)i * 0x90u);
        SlotInfo info;
        int32_t score;
        if (i == param_3) continue;
        if ((slot & 0xfffu) == 0) continue;
        if (param_1 == param_2) {
            CALL_CDECL(0x5add60, param_2, (uint32_t)i, (uint32_t)(uintptr_t)&info);
        } else {
            CALL_CDECL(0x5addc0, param_2, (uint32_t)i, (uint32_t)(uintptr_t)&info);
        }
        score = 0;
        if (param_4 != 0 && info.f1 >= 0) {
            score = info.f1;
        }
        if (param_5 != 0 && score <= info.f2) {
            score = info.f2;
        }
        if (score > bestScore) {
            bestScore = score;
            bestIdx = i;
        }
    }
    return bestIdx;
}
