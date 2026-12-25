#include "../decomp.h"

/* constructor for the "sp_summon" effect object: builds sub-objects, strings, and its first animation */
GAME_FN(0x44fcc0, THISCALL, uint32_t, SpSummonEffect_Construct, (uint32_t self, uint32_t param2, uint32_t param3)) {
    uint8_t *s = (uint8_t *)(uintptr_t)self;
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t tmp[4] = {0, 0, 0, 0};

    CALL(ScreenObject_Construct, self, 1);
    *(uint32_t *)(s + 0x10) = 0;
    CALL(CardArt_ConstructBase, (uint32_t)(uintptr_t)(s + 0x24));

    *(uint32_t *)(s + 0x28) = 0xffffffffu;
    *(uint32_t *)(s + 0x30) = 0;
    *(uint32_t *)(s + 0x2c) = ADDR(SharedRef_CardPictureVtable);
    *(uint32_t *)(s + 0x38) = 0;
    *(uint32_t *)(s + 0x34) = 0;

    CALL(SharedRef_InitCardPicture, (uint32_t)(uintptr_t)(s + 0x3c), 0, 0);
    CALL(SharedRef_InitCardPicture, (uint32_t)(uintptr_t)(s + 0x4c), 0, 0);
    CALL(SharedRef_InitCardPicture, (uint32_t)(uintptr_t)(s + 0x5c), 0, 0);
    CALL(SharedRef_InitCardPicture, (uint32_t)(uintptr_t)(s + 0x6c), 0, 0);

    CALL(ImageList_ConstructBase, (uint32_t)(uintptr_t)(s + 0x7c));
    CALL(Vector_ConstructWithAlloc, (uint32_t)(uintptr_t)(s + 0xd8), (uint32_t)(uintptr_t)(frame + 0x13));

    *(uint32_t *)(s + 0x7c) = ADDR(ImageList_Vtable);
    *(uint8_t  *)(s + 0xe8) = 0;
    *(uint32_t *)(s + 0xf4) = 0;
    *(uint32_t *)(s + 0xf0) = 0;
    *(uint32_t *)(s + 0xec) = 0;

    *(uint8_t  *)(s + 0xf8) = (uint8_t)param3;
    CALL(String_Tidy, (uint32_t)(uintptr_t)(s + 0xf8), 0);

    *(uint32_t *)(s + 0x7c) = ADDR(Layout_Vtable);
    CALL(Surface_Construct, (uint32_t)(uintptr_t)(s + 0x108));

    *(uint32_t *)(s) = ADDR(SpSummonEffect_Vtable);
    *(uint32_t *)(s + 0xc) = 0x110;

    {
        uint32_t v = (uint32_t)*(uint16_t *)(uintptr_t)param3;
        uint64_t r = CALL64(Place_GetScreenPos, v & 1u, (v >> 1) & 0x1fu, (v >> 6) & 0xffu);
        *(uint32_t *)(s + 0x14) = (uint32_t)r;
        *(uint32_t *)(s + 0x18) = (uint32_t)(r >> 32);
        *(uint16_t *)(s + 0x1c) = (uint16_t)v;
        *(uint32_t *)(s + 0x20) = (v & 0x8000u) ? param2 : 0;
    }

    {
        uint32_t r1 = CALL(String_Construct, (uint32_t)(uintptr_t)(frame + 0x38), STR(0x5ebcf8, "duel/effect/sp_summon.txt"), (uint32_t)(uintptr_t)(frame + 0x5c));
        uint32_t r2 = CALL(String_Construct, (uint32_t)(uintptr_t)(frame + 0x28), STR(0x5eb5e0, "Mege/y/"), (uint32_t)(uintptr_t)(frame + 0x58));
        uint32_t vt;

        CALL(String_Concat, (uint32_t)(uintptr_t)tmp, r2, r1);

        vt = *(uint32_t *)(s + 0x7c);
        CALL_THIS(*(uint32_t *)(uintptr_t)vt, (uint32_t)(uintptr_t)(s + 0x7c), tmp[0], tmp[1], tmp[2], tmp[3]);

        CALL(String_Tidy, (uint32_t)(uintptr_t)(frame + 0x28), 1);

        {
            uint32_t buf = *(uint32_t *)(frame + 0x3c);
            if (buf != 0) {
                uint8_t *p = (uint8_t *)(uintptr_t)(buf - 1);
                uint8_t c = *p;
                if (c == 0 || c == 0xff) {
                    CALL(Mem_Free, (uint32_t)(uintptr_t)p);
                } else {
                    *p = (uint8_t)(c - 1);
                }
            }
        }
    }

    {
        uint32_t *counter = (uint32_t *)(frame + 0x5c);
        *counter = 0;
        for (;;) {
            uint32_t f = (uint32_t)*(uint16_t *)(s + 0x1c);
            uint32_t idx = *counter + (((f >> 14) & 1u) * 4u);
            uint32_t vt = *(uint32_t *)(s + 0x7c);
            CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 8u), (uint32_t)(uintptr_t)(s + 0x7c), idx, 0xffffffffu);
            {
                uint32_t n = *counter + 1;
                *counter = n;
                if ((int32_t)n >= 4) break;
            }
        }
    }

    CALL(CardArt_SetCard, (uint32_t)(uintptr_t)(s + 0x24), *(uint32_t *)(s + 0x20));

    {
        uint8_t d = Duel_Seats;
        uint32_t f = (uint32_t)*(uint16_t *)(s + 0x1c);
        uint32_t t = ((f >> 14) & 1u) + ((((~(uint32_t)d) & 1u) ^ ((~f) & 1u)) * 2u);
        uint32_t id = t * 0x5au;
        uint32_t res = CALL(CardArt_GetFieldPicture, (uint32_t)(uintptr_t)(s + 0x24), id);
        uint32_t vt = *(uint32_t *)(uintptr_t)res;
        uint32_t *p1c = (uint32_t *)(frame + 0x1c);
        uint32_t *p18 = (uint32_t *)(frame + 0x18);

        CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 0x38u), res, (uint32_t)(uintptr_t)p1c, (uint32_t)(uintptr_t)p18);

        {
            uint32_t a = *p1c;
            uint32_t b = *p18;
            uint32_t vt108 = *(uint32_t *)(s + 0x108);
            CALL_THIS(*(uint32_t *)(uintptr_t)(vt108 + 0x68u), (uint32_t)(uintptr_t)(s + 0x108), a, b, 0);
            CALL(Surface_BlitConvert, (uint32_t)(uintptr_t)(s + 0x108), res, 0, 0, 0, 0, 0);
            vt108 = *(uint32_t *)(s + 0x108);
            CALL_THIS(*(uint32_t *)(uintptr_t)(vt108 + 0xacu), (uint32_t)(uintptr_t)(s + 0x108), res, 0, 0, 0x40, 0, 0, 0);
        }
    }

    CALL(Sound_Play, 0x1000000eu, 0);

    return self;
}
