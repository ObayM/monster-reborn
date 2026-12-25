#include "../decomp.h"

/* checks that a resource has entry 0x5f8 and that entries 0x605..0x608 are all non-negative */
GAME_FN(0x5bbfd0, CDECLCALL, uint32_t, sub_5bbfd0, (uint32_t a)) {
    if (CALL(Field_CountActive, a, 0x5f8) == 0) {
        return 0;
    }
    if ((int32_t)CALL(Field_FindFaceUpSpell, a, 0x605) < 0) {
        return 0;
    }
    if ((int32_t)CALL(Field_FindFaceUpSpell, a, 0x606) < 0) {
        return 0;
    }
    if ((int32_t)CALL(Field_FindFaceUpSpell, a, 0x607) < 0) {
        return 0;
    }
    return (int32_t)CALL(Field_FindFaceUpSpell, a, 0x608) >= 0;
}
