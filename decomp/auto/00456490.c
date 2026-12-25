#include "../decomp.h"

/* initializes a card-list object and lazily creates the shared card-list loaders */
GAME_FN(0x456490, THISCALL, uint32_t, CardList_Init_456490,
        (uint8_t *self, uint32_t arg2, uint16_t *arg3, uint16_t *arg4))
{
    uint32_t temp[4];
    uint8_t *obj;

    CALL(sub_45cf80, self, 1);
    *(uint32_t *)(self + 0x10) = 0;
    *(uint32_t *)(self + 0x1c) = 0x5da888;

    {
        uint32_t old = GAME_VAR(uint32_t, 0x5f2ff0);
        GAME_VAR(uint32_t, 0x5f2ff0) = old + 1;

        if (old == 0) {
            uint8_t *p;

            p = (uint8_t *)CALL(new_54a1d0, 0x8c);
            if (p == 0) {
                GAME_VAR(uint8_t *, 0x5f2ff8) = 0;
            } else {
                CALL(Ctor_413890, p);
                p[0x7c] = (uint8_t)(uint32_t)arg4;
                CALL(RefString_Release, p + 0x7c, 0);
                *(uint32_t *)p = 0x5da45c;
                GAME_VAR(uint8_t *, 0x5f2ff8) = p;
            }

            p = (uint8_t *)CALL(new_54a1d0, 0x8c);
            if (p == 0) {
                p = 0;
            } else {
                uint8_t alloc_dummy = ORIG_STACK(uint8_t, 0x13);
                CALL(Ctor_413890, p);
                CALL(sub_486050, p + 0x7c, &alloc_dummy);
                *(uint32_t *)p = 0x5da45c;
            }
            GAME_VAR(uint8_t *, 0x5f2ff4) = p;

            ((uint8_t *)temp)[0] = (uint8_t)(uint32_t)arg4;
            CALL(RefString_Release, temp, 0);
            CALL(String_AssignN, temp, STR(0x5eb89c, "Mege/card/list_card.txt"), __builtin_strlen((char *)STR(0x5eb89c, "Mege/card/list_card.txt")));
            obj = GAME_VAR(uint8_t *, 0x5f2ff8);
            {
                uint32_t vtbl = *(uint32_t *)obj;
                uint32_t fn = *(uint32_t *)vtbl;
                CALL_THIS(fn, obj, temp[0], temp[1], temp[2], temp[3]);
            }

            ((uint8_t *)temp)[0] = (uint8_t)(uint32_t)arg4;
            CALL(RefString_Release, temp, 0);
            CALL(String_AssignN, temp, STR(0x5eb884, "Mege/mini/list_card.txt"), __builtin_strlen((char *)STR(0x5eb884, "Mege/mini/list_card.txt")));
            obj = GAME_VAR(uint8_t *, 0x5f2ff4);
            {
                uint32_t vtbl = *(uint32_t *)obj;
                uint32_t fn = *(uint32_t *)vtbl;
                CALL_THIS(fn, obj, temp[0], temp[1], temp[2], temp[3]);
            }

            obj = GAME_VAR(uint8_t *, 0x5f2ff8);
            {
                uint8_t *r = (uint8_t *)CALL(sub_417f40, obj, 0);
                uint32_t vtbl = *(uint32_t *)r;
                uint32_t fn = *(uint32_t *)(vtbl + 0x38);
                CALL_THIS(fn, r, (uint32_t *)0x5f2ffc, (uint32_t *)0x5f3000);
            }

            obj = GAME_VAR(uint8_t *, 0x5f2ff4);
            {
                uint8_t *r = (uint8_t *)CALL(sub_417f40, obj, 0);
                uint32_t vtbl = *(uint32_t *)r;
                uint32_t fn = *(uint32_t *)(vtbl + 0x38);
                CALL_THIS(fn, r, (uint32_t *)0x5f3004, (uint32_t *)0x5f3008);
            }
        }
    }

    *(uint32_t *)self = 0x5db3e4;

    {
        uint32_t word = *(uint16_t *)arg4;
        uint32_t mask = (word & 0x8000) ? 0xffffffffu : 0;
        *(uint32_t *)(self + 0x14) = arg2 & mask;
    }
    *(uint16_t *)(self + 0x1a) = *(uint16_t *)arg3;
    *(uint16_t *)(self + 0x18) = *(uint16_t *)arg4;
    *(uint32_t *)(self + 0x0c) = 0x110;

    return (uint32_t)self;
}
