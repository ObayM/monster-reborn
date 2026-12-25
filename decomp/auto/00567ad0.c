#include "../cards.h"

/* a fusion monster: its type is still a monster's race and its frame says fusion */
GAME_FN(0x567ad0, CDECLCALL, uint32_t, Card_IsFusion, (uint32_t value)) {
    uint16_t type = TYPE(value);
    if (type >= TYPE_TRAP) {
        return 0;
    }
    return (uint16_t)CALL(Card_Frame, value) == 2;
}
