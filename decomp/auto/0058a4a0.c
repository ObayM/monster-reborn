#include "../decomp.h"

typedef struct ActionSlot ActionSlot;
struct ActionSlot {
    uint16_t cardId; /* 0x00 */
    uint16_t flags;  /* 0x02 */
    uint16_t f4;     /* 0x04 */
    uint16_t f6;     /* 0x06 */
    uint16_t f8;     /* 0x08 */
};
_Static_assert(offsetof(ActionSlot, cardId) == 0 && offsetof(ActionSlot, flags) == 2 &&
               offsetof(ActionSlot, f4) == 4 && offsetof(ActionSlot, f6) == 6 &&
               offsetof(ActionSlot, f8) == 8, "ActionSlot");

/* validates a card action slot table entry and dispatches on the current game mode byte */
GAME_FN(0x58a4a0, CDECLCALL, uint16_t, sub_58a4a0, (ActionSlot *self)) {
    uint32_t flags = self->flags;
    uint32_t bit0 = flags & 1;
    uint32_t idx = (flags >> 1) & 0x1f;
    uint32_t tableVal = *(const uint32_t *)(Place_Card + idx * 144u + bit0 * 3396u);
    uint8_t mode;

    if ((tableVal & 0xfff) != self->cardId)
        return 0;

    mode = GAME_VAR(uint8_t, Ask_RunStep);
    if (mode == 0x64) {
        CALL(Trigger_Release);
        return 0;
    }
    if (mode == 0x7f) {
        uint32_t id = CALL(Card_Kind, (uint32_t)self->cardId) & 0xffff;
        if (id == 0x447) {
            uint32_t w2 = self->flags;
            uint32_t b = w2 & 1;
            uint32_t g = (((GAME_VAR(uint32_t, Summon_Target) >> 1) & 0x1f) << 8) | b;
            uint32_t l = (((w2 >> 1) & 0x1f) << 8) | b;
            CALL(Event_AddLink, b, l, g, 6);
        } else if (id == 0x488) {
            uint32_t w2 = self->flags;
            uint32_t b = w2 & 1;
            uint32_t g = (((GAME_VAR(uint32_t, Summon_Target) >> 1) & 0x1f) << 8) | b;
            uint32_t l = (((w2 >> 1) & 0x1f) << 8) | b;
            CALL(Place_LinkEquip, b, l, g);
        }
        return 100;
    }
    if (mode == 0x80) {
        uint32_t combined = ((uint32_t)self->f8 << 16) | self->f6;
        uint16_t w4 = self->f4;
        uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0xc);
        *slot = combined;
        if ((w4 & 4) == 0 && (w4 & 0xe000) == 0x4000) {
            if (CALL(Grave_FindCard, bit0, (uint32_t)slot) != 0) {
                if (CALL(Field_CountFreeZones, (uint32_t)(self->flags & 1)) != 0) {
                    if (CALL(Player_CanSpecialSummon, (uint32_t)(self->flags & 1)) != 0) {
                        uint32_t b;
                        CALL(Trigger_Hold);
                        b = self->flags & 1;
                        CALL(Summon_Special, b, (uint32_t)slot, 1, 0, 0x20, 0xe, b);
                        return 0x7f;
                    }
                }
            }
        }
        if ((CALL(Card_SpellIcon, (uint32_t)self->cardId) & 0xffff) == 3)
            *(uint8_t *)((uint8_t *)self + 4) |= 8;
        return 0;
    }
    return 0;
}
