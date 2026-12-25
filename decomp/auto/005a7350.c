#include "../decomp.h"

GAME_FN(0x5a7350, CDECLCALL, int32_t, Standby_RevivalJam, (uint32_t cardId)) {
    int32_t slot = (int32_t)CALL(Player_FindMark, cardId, 0x57d);
    if (slot < 0) {
        return 1;
    }

    uint32_t parity = cardId & 1u;
    uint16_t entry = *(uint16_t *)(ADDR(Player_MarkKind) + (uint32_t)slot * 2u + parity * 0xd44u);

    if ((entry & 0x00f0u) != 0) {
        return 1;
    }

    uint32_t value = (entry >> 8) & 0xffu;

    CALL(Player_DropMark, cardId, 0x57d, 0);

    if (CALL(Player_CanSpecialSummon, cardId) == 0) {
        return 0;
    }
    if (CALL(Field_CountFreeZones, cardId) == 0) {
        return 0;
    }
    if ((int32_t)CALL(Grave_FindCopy, cardId, value) < 0) {
        return 0;
    }

    uint32_t cardEventId = CALL(Card_FromKind, 0x57d);
    CALL(Event_ShowEffectAt, cardId, 0xe, cardEventId, value);

    uint32_t result = CALL(Grave_FindCopy, cardId, value, 1, 1, 0x20, 0xe, cardId);
    uint32_t target = ADDR(Player_Grave) + (result + parity * 0x351u) * 4u;

    CALL(Summon_Special, cardId, target, 1, 1, 0x20, 0xe, cardId);
    return 0;
}
