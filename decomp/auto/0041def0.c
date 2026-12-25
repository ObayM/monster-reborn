#include "../decomp.h"

/* initializes a list node with a null object and no shared reference */
GAME_FN(0x41def0, THISCALL, uint32_t, SharedRef_InitEmptyCardView, (uint32_t self)) {
    return CALL(SharedRef_InitCardView, self, 0, 0);
}
