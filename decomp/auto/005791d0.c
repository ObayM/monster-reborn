#include "../decomp.h"

/* scans one side's card table for a matching card and raises event 0xd when found */
GAME_FN(0x5791d0, CDECLCALL, uint32_t, sub_5791d0, (uint32_t param1, uint32_t param2, uint32_t param3))
{
    uint32_t side = param1 & 1;
    uint32_t off = side * 0xd44;
    uint32_t cur = Player_Deck + off;
    uint32_t w0 = (uint32_t)*(volatile uint16_t *)(Player_HandCount + off);
    int32_t i = 0;

    if ((w0 & 0xff00) == 0) {
        return 0;
    }

    for (;;) {
        uint32_t intId = CALL(Card_FromKind, param2);
        uint32_t id = (uint32_t)*(volatile uint16_t *)(cur) & 0xfff;
        if (CALL(Card_SameName, id, intId) != 0) {
            uint32_t entry = *(volatile uint32_t *)(cur);
            uint32_t value = ((entry >> 12) & 1) + ((entry >> 24) & 0x7f) * 2;
            CALL(Event_PutOnField, param1, 0xd, value, param1, param3, 1, 0);
            return 1;
        }
        {
            uint32_t w = (uint32_t)*(volatile uint16_t *)(Player_HandCount + off);
            i = i + 1;
            cur = cur + 4;
            if (!(i < (int32_t)(w >> 8))) {
                return 0;
            }
        }
    }
}
