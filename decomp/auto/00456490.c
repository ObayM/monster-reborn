#include "../decomp.h"

/* initializes a card-list object and lazily creates the shared card-list loaders */
GAME_FN(0x456490, THISCALL, uint32_t, LinkEffect_Construct,
        (uint8_t *self, uint32_t arg2, uint16_t *arg3, uint16_t *arg4))
{
    uint32_t temp[4];
    uint8_t *obj;

    CALL(ScreenObject_Construct, self, 1);
    *(uint32_t *)(self + 0x10) = 0;
    *(uint32_t *)(self + 0x1c) = ADDR(CardArt_Vtable);

    {
        uint32_t old = CardArt_Users;
        CardArt_Users = old + 1;

        if (old == 0) {
            uint8_t *p;

            p = (uint8_t *)CALL(Mem_Alloc, 0x8c);
            if (p == 0) {
                GAME_VAR(uint8_t *, ADDR(CardArt_FullList)) = 0;
            } else {
                CALL(ImageList_Construct, p);
                p[0x7c] = (uint8_t)(uint32_t)arg4;
                CALL(String_Tidy, p + 0x7c, 0);
                *(uint32_t *)p = ADDR(Layout_Vtable);
                GAME_VAR(uint8_t *, ADDR(CardArt_FullList)) = p;
            }

            p = (uint8_t *)CALL(Mem_Alloc, 0x8c);
            if (p == 0) {
                p = 0;
            } else {
                uint8_t alloc_dummy = ORIG_STACK(uint8_t, 0x13);
                CALL(ImageList_Construct, p);
                CALL(Vector_ConstructWithAlloc, p + 0x7c, &alloc_dummy);
                *(uint32_t *)p = ADDR(Layout_Vtable);
            }
            GAME_VAR(uint8_t *, ADDR(CardArt_MiniList)) = p;

            ((uint8_t *)temp)[0] = (uint8_t)(uint32_t)arg4;
            CALL(String_Tidy, temp, 0);
            CALL(String_AssignN, temp, STR(0x5eb89c, "Mege/card/list_card.txt"), __builtin_strlen((char *)STR(0x5eb89c, "Mege/card/list_card.txt")));
            obj = GAME_VAR(uint8_t *, ADDR(CardArt_FullList));
            {
                uint32_t vtbl = *(uint32_t *)obj;
                uint32_t fn = *(uint32_t *)vtbl;
                CALL_THIS(fn, obj, temp[0], temp[1], temp[2], temp[3]);
            }

            ((uint8_t *)temp)[0] = (uint8_t)(uint32_t)arg4;
            CALL(String_Tidy, temp, 0);
            CALL(String_AssignN, temp, STR(0x5eb884, "Mege/mini/list_card.txt"), __builtin_strlen((char *)STR(0x5eb884, "Mege/mini/list_card.txt")));
            obj = GAME_VAR(uint8_t *, ADDR(CardArt_MiniList));
            {
                uint32_t vtbl = *(uint32_t *)obj;
                uint32_t fn = *(uint32_t *)vtbl;
                CALL_THIS(fn, obj, temp[0], temp[1], temp[2], temp[3]);
            }

            obj = GAME_VAR(uint8_t *, ADDR(CardArt_FullList));
            {
                uint8_t *r = (uint8_t *)CALL(ImageList_Get, obj, 0);
                uint32_t vtbl = *(uint32_t *)r;
                uint32_t fn = *(uint32_t *)(vtbl + 0x38);
                CALL_THIS(fn, r, (uint32_t *)ADDR(CardArt_FullWidth), (uint32_t *)ADDR(CardArt_FullHeight));
            }

            obj = GAME_VAR(uint8_t *, ADDR(CardArt_MiniList));
            {
                uint8_t *r = (uint8_t *)CALL(ImageList_Get, obj, 0);
                uint32_t vtbl = *(uint32_t *)r;
                uint32_t fn = *(uint32_t *)(vtbl + 0x38);
                CALL_THIS(fn, r, (uint32_t *)ADDR(CardArt_MiniWidth), (uint32_t *)ADDR(CardArt_MiniHeight));
            }
        }
    }

    *(uint32_t *)self = ADDR(LinkEffect_Vtable);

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
