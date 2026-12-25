#include "../decomp.h"

GAME_FN(0x567990, CDECLCALL, uint32_t, Card_IsEffectMonster, (uint32_t param)) {
    uint32_t v1;
    uint32_t edi;

    v1 = CALL(Card_Type, param) & 0xffff;
    if (v1 >= 0x15) {
        return 0;
    }

    edi = 0;
    if ((CALL(Card_Frame, param) & 0xffff) == 1) {
        edi = 1;
    }

    v1 = CALL(Card_Kind, param) & 0xffff;
    if (v1 == 0x4d9 || v1 == 0x2da || v1 == 0x32c || v1 == 0x536 || v1 == 0x5f6) {
        edi = 1;
    }
    return edi;
}
