#include "../decomp.h"

/* initializes the card-back screen: loads strings, configures UI panels, and signals completion */
GAME_FN(0x4760a0, THISCALL, uint32_t, SideDeck_Start, (void *self))
{
    uint32_t obj_c, vtbl, ebp1, eax1, tmp;
    uint32_t str1[4] = {0, 0, 0, 0};
    uint32_t str2[4] = {0, 0, 0, 0};
    uint8_t alloc1 = 0, alloc2 = 0;
    uint32_t v[4] = {0, 0, 0, 0};
    uint32_t v2[4];
    uint32_t index = 0;
    uint32_t out18 = 0, out1c = 0;

    SideDeck_Current = (SideDeck *)((uint32_t)self);

    obj_c = FIELD(uint32_t, self, 0xc);
    CALL(KeyBindings_IgnoreUntilUpdate, obj_c + 0x410);

    vtbl = FIELD(uint32_t, (void *)(obj_c + 0x248), 0);
    CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0x18), obj_c + 0x248);

    ebp1 = CALL(String_Construct, (uint32_t)str1, STR(0x5ec3d8, "deck_c/kabegami.txt"), (uint32_t)&alloc1);
    eax1 = CALL(String_Construct, (uint32_t)str2, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&alloc2);

    CALL(String_Concat, (uint32_t)v, eax1, ebp1);

    tmp = FIELD(uint32_t, self, 0x10);
    CALL_THIS(FIELD(uint32_t, (void *)tmp, 0), (uint32_t)self + 0x10,
              v[0], v[1], v[2], v[3]);

    CALL(String_Tidy, (uint32_t)str2, 1);
    CALL(String_Tidy, (uint32_t)str1, 1);

    CALL(DeckCardInfo_SetMode, (uint32_t)self + 0xa0, 1);

    eax1 = CALL(Mouse_Get);

    v2[0] = ADDR(InputRef_Vtable);
    v2[1] = eax1;
    v2[2] = 0;
    v2[3] = 0;
    CALL(Button_Load, (uint32_t)self + 0x1148, STR(0x5ec44c, "deck_c/btn_back.txt"),
              v2[0], v2[1], v2[2], v2[3]);

    tmp = FIELD(uint32_t, self, 0x60);
    {
        uint32_t vt60 = FIELD(uint32_t, (void *)tmp, 0);
        CALL_THIS(FIELD(uint32_t, (void *)vt60, 0), tmp, (uint32_t)&index);
    }

    tmp = FIELD(uint32_t, self, 0x10);
    CALL_THIS(FIELD(uint32_t, (void *)tmp, 0x8), (uint32_t)self + 0x10,
              index, 0xffffffffu);

    tmp = FIELD(uint32_t, self, 0x38);
    FIELD(uint32_t, (void *)(tmp + index * 4), 0) = 0;

    tmp = FIELD(uint32_t, self, 0x70);
    {
        uint32_t obj70 = FIELD(uint32_t, (void *)(tmp + index * 8 + 4), 0);
        uint32_t vt70 = FIELD(uint32_t, (void *)obj70, 0);
        CALL_THIS(FIELD(uint32_t, (void *)vt70, 0x38), obj70,
                  (uint32_t)&out1c, (uint32_t)&out18);
    }

    {
        uint32_t obj48c = (uint32_t)self + 0x48c;
        uint32_t vt48c = FIELD(uint32_t, (void *)obj48c, 0);
        CALL_THIS(FIELD(uint32_t, (void *)vt48c, 0x68), obj48c,
                  out1c, out18, 0);
    }

    CALL(DeckTable_Load, (uint32_t)self + 0x518, 1, 1);

    tmp = (uint32_t)Game_Instance;
    FIELD(uint8_t, (void *)tmp, 0x389) = 0;

    return CALL(Sound_Play, 0x20000003u, 0xf);
}
