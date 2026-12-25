#include "../decomp.h"

/* walks a global pointer vector: drops entries whose check (IsFlag4Clear_4940c0) returns 0, calls vtable[1] on the rest */
GAME_FN(0x4940d0, CDECLCALL, void, sub_4940d0, (void)) {
    uint32_t *esi = GAME_VAR(uint32_t *, 0x5f3494);
    if (esi == GAME_VAR(uint32_t *, 0x5f3498)) {
        return;
    }
    uint32_t *edi = esi + 1;
    do {
        uint32_t r = CALL(IsFlag4Clear_4940c0, *esi);
        if ((r & 0xff) == 0) {
            uint32_t *end = GAME_VAR(uint32_t *, 0x5f3498);
            uint32_t *p = edi;
            if (p != end) {
                do {
                    *(uint32_t *)((char *)esi + ((char *)p - (char *)edi)) = *p;
                    p++;
                } while (p != end);
            }
            GAME_VAR(uint32_t *, 0x5f3498) = GAME_VAR(uint32_t *, 0x5f3498) - 1;
        } else {
            uint32_t obj = *esi;
            CALL_THIS(((uint32_t *)*(uint32_t *)obj)[1], obj);
            esi++;
            edi++;
        }
    } while (esi != GAME_VAR(uint32_t *, 0x5f3498));
}
