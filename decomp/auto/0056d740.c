#include "../decomp.h"

GAME_FN(0x56d740, CDECLCALL, uint32_t, Place_CountAffecting, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint32_t id = CALL(Card_FromKind, param3);
    uint16_t v = (uint16_t)CALL(Card_Type, id);
    if (v == 0x16) {
        if (CALL(Monster_IgnoresSpells, param1, param2) != 0) {
            return 0;
        }
    }
    return CALL(Place_CountAttached, param1, param2, param3);
}
