#include "../decomp.h"

/* advances a small packet/state machine and returns the next state code */
GAME_FN(0x58eae0, CDECLCALL, uint32_t, sub_58eae0, (uint8_t *param_1)) {
    uint32_t uVar2 = CALL(Effect_GetTarget, param_1, 0);
    uint32_t state = GAME_VAR(uint8_t, Ask_RunStep);

    switch (state) {
    case 1: {
        uint32_t arg = ((uint32_t)(uint16_t)(((uint32_t)*(uint16_t *)(param_1 + 2)) << 15)) | 0x60u;
        uint32_t r = CALL(Event_Post, arg, 1u, 0u, 0u);
        return r & 0xffff0000u;
    }
    case 0x78: {
        uint32_t r = CALL(Deck_SendKindToGrave, (uint32_t)(param_1[2] & 1), 0x4eau, 0u, 0u);
        return (r & 0xffff0000u) | 1u;
    }
    case 0x7d: {
        uint32_t r = CALL(Field_UpdateNegation);
        return (r & 0xffff0000u) | 1u;
    }
    case 0x7e: {
        uint32_t arg2 = (((uint32_t)GAME_VAR(uint8_t, 0xa55c8b) << 8) |
                         (uint32_t)param_1[2]) & 0xff01u;
        uint32_t r = CALL(Place_LinkEquip, (uint32_t)(param_1[2] & 1), arg2, uVar2);
        return (r & 0xffff0000u) | 0x7du;
    }
    case 0x7f: {
        uint32_t v = CALL(Field_FindFreeSpellZone, (uint32_t)(param_1[2] & 1));
        uint8_t uVar1 = (uint8_t)v;
        uint32_t oldWord = GAME_VAR(uint16_t, Ask_RunStep);
        GAME_VAR(uint16_t, Ask_RunStep) = (uint16_t)((oldWord & 0xffu) | ((uint32_t)uVar1 << 8));
        uint32_t r = CALL(Deck_SummonKind, (uint32_t)(param_1[2] & 1), 0x4eau, (uint32_t)uVar1);
        return (r & 0xffff0000u) | 0x7eu;
    }
    case 0x80: {
        uint32_t r = CALL(Deck_CountKind, (uint32_t)(param_1[2] & 1), 0x4eau);
        if (r != 0) {
            uint32_t uVar4 = CALL(Card_FromKind, 0x4eau);
            r = CALL(Field_HasRoomForSpell, (uint32_t)(param_1[2] & 1), uVar4);
            if (r != 0) {
                r = CALL(Effect_TargetIsThere, param_1, 0u, 0u);
                if (r != 0) {
                    r = CALL(Target_Equip, param_1, uVar2);
                    if (r != 0)
                        return (r & 0xffff0000u) | 0x7fu;
                }
            }
        }
        return (r & 0xffff0000u) | 0x78u;
    }
    default:
        return (state == 0) ? 0xffff0000u : 0u;
    }
}
