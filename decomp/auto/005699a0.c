#include "../decomp.h"

/* face-up cards of this kind whose effect works */
GAME_FN(0x5699a0, CDECLCALL, uint32_t, Field_CountActive, (uint32_t a, uint32_t b)) {
    return CALL(Field_CountActiveExcept, a, b, 0xffffffff);
}
