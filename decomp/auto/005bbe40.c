#include "../decomp.h"

GAME_FN(0x5bbe40, CDECLCALL, uint32_t, Chain_Run, (void)) {
    if (Chain_BuildState & 1) {
        return CALL_CDECL(AT_Chain_Build);
    }
    if (GAME_VAR(uint8_t, ADDR(Chain_ResolveState)) & 1) {
        return CALL_CDECL(AT_Chain_Resolve);
    }
    if (Waiting_Count == 0) {
        if (GAME_VAR(uint32_t, ADDR(Chain_AskState)) & 0x2000) {
            if (CALL(Chain_AskTriggered) != 0) {
                Chain_AskState &= 0xdfff;
            }
            return 1;
        }
        return 0;
    }
    int32_t esi = 0;
    uint32_t edi = ADDR(Chain_Links);
    Chain_Count = 0;
    do {
        CALL(MemCopy, edi, edi - 0x280, 0x14);
        uint16_t c = (uint16_t)(Chain_Count + 1);
        Chain_Count = c;
        if (c >= 0x10) break;
        esi++;
        edi += 0x14;
    } while (esi < (int32_t)Waiting_Count);

    int32_t n = (int32_t)Waiting_Count;
    if (esi < n && (n - esi) > 0) {
        int32_t ebx = 0;
        uint32_t src = ADDR(Waiting_Effects) + (uint32_t)esi * 0x14;
        uint32_t dst = ADDR(Waiting_Effects);
        int32_t lim;
        do {
            CALL(MemCopy, dst, src, 0x14);
            lim = (int32_t)Waiting_Count - esi;
            ebx++;
            src += 0x14;
            dst += 0x14;
        } while (ebx < lim);
    }
    Waiting_Count = (uint16_t)(Waiting_Count - (uint16_t)esi);
    Chain_BuildState = (Chain_Count != 0) ? 1 : 0;
    return 1;
}
