#include "../cards.h"
#include "../types/std.h"

/* One step of the flash on a view record: the first step arms it, later ones ask the record
 * whether it has finished. Returns true while the flash still runs. */
static int Flash_Step(void *record)
{
    if (STEP == 0) {
        NEXT_STEP();
        FIELD(uint32_t, record, 0x18) = 1;
        FIELD(uint32_t, record, 0x1c) = 0x100;
        return 1;
    }
    return (uint8_t)VCALL(record, 4) != 0;
}

/* Looks up the record for the currently signaled event index/kind, arms it (or runs its check)
 * and updates the 7-bit step counter in Command_State. */
GAME_FN(0x404460, CDECLCALL, void, Command_FlashCard, (void)) {
    uint32_t spot = Event_Arg2;             /* index in the high byte, the card's kind in the low one */
    uint32_t index = (spot >> 8) & 0xff;
    uint32_t kind = spot & 0xff;
    uint32_t view = Event_Arg1;

    if (GAME_VAR(uint8_t, ADDR(Event_Arg3)) & 1) {
        NEXT_STEP();
        if (STEP >= 15) {
            END_COMMAND();
        } else if (STATE & 2) {
            CALL(FieldView_MarkZone, view, index + kind);
        }
        return;
    }

    if (kind == KIND_FLAME_SWORDSMAN) {
        void *pile = (void *)CALL(CardViews_GetPile, view, KIND_FLAME_SWORDSMAN);
        if (!Flash_Step(pile)) END_COMMAND();
        return;
    }

    void *record = (void *)CALL(CardViews_Get, view, kind, index);
    if (record && Flash_Step(record)) return;
    END_COMMAND();
}
