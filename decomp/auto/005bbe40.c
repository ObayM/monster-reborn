#include "../types/chain.h"

/* moves the waiting effects onto the chain, or runs the next step of building, resolving or asking */
GAME_FN(0x5bbe40, CDECLCALL, uint32_t, Chain_Run, (void)) {
    if (GAME_VAR(uint8_t, ADDR(Chain_BuildState)) & 1) {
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

    int32_t taken = 0;
    uint32_t dst = ADDR(Chain_Links);
    Chain_Count = 0;
    do {
        CALL(MemCopy, dst, dst - offsetof(ChainState, links), sizeof(Effect));
        uint16_t count = (uint16_t)(Chain_Count + 1);
        Chain_Count = count;
        if (count >= 16) break;
        taken++;
        dst += sizeof(Effect);
    } while (taken < (int32_t)Waiting_Count);

    int32_t total = (int32_t)Waiting_Count;
    if (taken < total && (total - taken) > 0) {
        int32_t moved = 0;
        uint32_t src = ADDR(Waiting_Effects) + (uint32_t)taken * sizeof(Effect);
        uint32_t rest = ADDR(Waiting_Effects);
        int32_t left;
        do {
            CALL(MemCopy, rest, src, sizeof(Effect));
            left = (int32_t)Waiting_Count - taken;
            moved++;
            src += sizeof(Effect);
            rest += sizeof(Effect);
        } while (moved < left);
    }
    Waiting_Count = (uint16_t)(Waiting_Count - (uint16_t)taken);
    Chain_BuildState = (Chain_Count != 0) ? 1 : 0;
    return 1;
}
