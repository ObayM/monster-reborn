#include "../decomp.h"

/* processes a card-slot action according to a global mode byte and returns a 16-bit status code */
typedef struct {
    uint16_t id;     /* 0x00 */
    uint16_t field2; /* 0x02 low bit selects slot 0/1 */
    uint8_t flags;   /* 0x04 */
} CardAction;

_Static_assert(offsetof(CardAction, id) == 0 &&
               offsetof(CardAction, field2) == 2 &&
               offsetof(CardAction, flags) == 4, "CardAction");

GAME_FN(0x585420, CDECLCALL, uint16_t, CardAction_Process, (CardAction *p))
{
    uint32_t sel;
    uint32_t mode;

    if ((p->flags & 4) != 0)
        return 0;

    mode = GAME_VAR(uint8_t, Ask_RunStep);
    sel = p->field2 & 1;

    if (mode == 0x7e) {
        uint32_t entry = CALL(Table_GetEntry, 1, 0, 0, 0xc, sel);
        CALL(Summon_Special, sel, entry, 1, 0, 0, 0xc, sel);
        return 0;
    }
    if (mode == 0x7f) {
        uint32_t id = CALL(Card_Kind, (uint32_t)p->id, 0);
        id &= 0xffff;
        CALL(Selection_Open, sel, 6, id, 0);
        return 0x7e;
    }
    if (mode == 0x80) {
        if (GAME_VAR(uint8_t, Player_FusionCount + sel * 0xd44) == 0)
            return 0;
        if (CALL(Field_CountFreeZones, sel) == 0)
            return 0;
        if (CALL(Player_CanSpecialSummon, sel) == 0)
            return 0;
        if ((((GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3) >> sel) & 1) {
            CALL(Cpu_PickCard, sel, (uint32_t)p->id, 0);
            return 0x7e;
        }
        CALL(Dialog_SetText, 0x1a);
        return 0x7f;
    }
    return 0;
}
