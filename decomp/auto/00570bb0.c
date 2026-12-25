#include "../decomp.h"

/* returns 1 if Field_CountActive(1 - arg, 0x5e7) is <= 0, else 0 */
GAME_FN(0x570bb0, CDECLCALL, uint32_t, sub_570bb0, (uint32_t a)) {
    int32_t r = (int32_t)CALL(Field_CountActive, 1u - a, 0x5e7u);
    return (r <= 0) ? 1u : 0u;
}
