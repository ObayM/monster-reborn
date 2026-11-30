#include "../decomp.h"

/* store a value into two fields of the object */
GAME_FN(0x544b20, THISCALL, void, sub_544b20, (uint32_t self, uint32_t value)) {
    *(uint32_t *)(self + 0x24) = value;
    *(uint32_t *)(self + 0x38) = value;
}
