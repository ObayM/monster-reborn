#include "../decomp.h"

/* two-phase routine: builds a shared object and appends it to a vector, then polls the vector */
typedef struct SharedRef16 {
    uint32_t f0; /* 0x00 */
    uint32_t f4; /* 0x04 */
    uint32_t f8; /* 0x08 */
    uint32_t fc; /* 0x0c */
} SharedRef16;
_Static_assert(offsetof(SharedRef16, f0) == 0 && offsetof(SharedRef16, f4) == 4 &&
               offsetof(SharedRef16, f8) == 8 && offsetof(SharedRef16, fc) == 12, "SharedRef16");

GAME_FN(0x409940, CDECLCALL, void, sub_409940, (void)) {
    uint32_t ecx0 = (GAME_VAR(uint32_t, Event_Current) & 0xffffu) >> 15;
    uint32_t state7 = GAME_VAR(uint32_t, Command_State) & 0x7fu;
    uint32_t eax0 = GAME_VAR(uint32_t, Event_Arg2) & 0xffffu;
    uint32_t esi0 = GAME_VAR(uint16_t, Event_Arg1);

    if (state7 == 0) {
        uint32_t orig = ORIG_STACK(uint32_t, 0x8);
        uint32_t edi = orig;
        uint8_t cl = (uint8_t)ecx0;
        cl ^= (uint8_t)orig;
        uint32_t ecx1 = ((uint32_t)cl) & 1u;
        ecx1 ^= edi;
        int32_t rem = (int32_t)eax0 % 5;
        uint32_t wordv = (ecx1 & 0xc00bu) | (((uint32_t)rem & 0xffu) << 6) | 0xau;
        uint32_t local_s = (orig & 0xffff0000u) | (wordv & 0xffffu);

        uint32_t obj = CALL(new_54a1d0, 0x130);
        uint32_t edi2;
        if (obj != 0) {
            edi2 = CALL(Effect_Init, obj, esi0, &local_s, 0);
        } else {
            edi2 = 0;
        }

        uint32_t P = GAME_VAR(uint32_t, 0x5f3280);
        SharedRef16 ref;
        ref.f4 = 0;        /* 0x04 */
        ref.f0 = 0x5da438; /* 0x00 */
        uint32_t container = P + 0x1328;
        ref.fc = 0;        /* 0x0c */
        ref.f8 = 0;        /* 0x08 */

        CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), &ref);

        if (edi2 != 0) {
            ref.f4 = edi2;
            ref.fc = (uint32_t)&ref;
            ref.f8 = (uint32_t)&ref;
        }

        uint32_t pos = *(uint32_t *)(container + 8);
        CALL(Vec16_Insert_40c3e0, container, pos, &ref);

        ref.f0 = 0x5da438;
        CALL(SharedRef_Release, &ref);

        uint32_t old = GAME_VAR(uint32_t, Command_State);
        uint32_t t = ((old + 1) ^ old) & 0x7fu;
        GAME_VAR(uint32_t, Command_State) = old ^ t;
        return;
    }

    if (state7 == 1) {
        uint32_t P = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t it = *(uint32_t *)(P + 0x132c);
        uint32_t end = *(uint32_t *)(P + 0x1330);
        if (it != end) {
            do {
                uint32_t o = *(uint32_t *)(it + 4);
                uint32_t vt = *(uint32_t *)o;
                uint8_t r = (uint8_t)CALL_THIS(((uint32_t *)vt)[1], o);
                if (r != 0) return;
                end = *(uint32_t *)(P + 0x1330);
                it += 0x10;
            } while (it != end);
        }
        uint32_t old = GAME_VAR(uint32_t, Command_State);
        GAME_VAR(uint32_t, Command_State) = old & 0xffffbfffu;
        return;
    }
}
