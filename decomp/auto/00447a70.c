#include "../decomp.h"

/* writes two fields of the object through output parameters */
GAME_FN(0x447a70, THISCALL, void, Button_GetPos, (void *self, uint32_t *out1, uint32_t *out2)) {
    *out1 = FIELD(uint32_t, self, 0xac);
    *out2 = FIELD(uint32_t, self, 0xb4);
}
