#include "../decomp.h"

/* sets three fields (0x08, 0x0c, 0x10) on the object */
GAME_FN(0x55c350, THISCALL, void, SetFields_55c350, (int this_, uint32_t a, uint32_t b, uint32_t c)) {
    *(uint32_t *)(this_ + 0x10) = c;
    *(uint32_t *)(this_ + 0x08) = a;
    *(uint32_t *)(this_ + 0x0c) = b;
}
