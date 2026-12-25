#include "../decomp.h"

/* builds the duel field/effect manager object and its subobjects */
GAME_FN(0x449330, THISCALL, uint8_t *, FieldView_Construct, (uint8_t *self)) {
    uint8_t alloc[2];
    uint32_t text_a[4];
    uint32_t text_b[4];
    uint32_t path[4];
    uint8_t *pictures;
    uint8_t *ground;
    uint8_t *fade;
    uint32_t *vtbl;
    uint32_t field_name;
    uint32_t prefix;
    uint32_t chinka_name;
    uint32_t prefix2;

    alloc[0] = ORIG_STACK(uint8_t, 0x12);
    alloc[1] = ORIG_STACK(uint8_t, 0x13);

    CALL(ScreenObject_Construct, self, 1);

    pictures = self + 0x28;
    CALL(ImageList_ConstructBase, pictures);
    CALL(Vector_Construct, pictures + 0x5c);
    FIELD(uint32_t, pictures, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, pictures, 0x6c) = 0;
    FIELD(uint32_t, pictures, 0x78) = 0;
    FIELD(uint32_t, pictures, 0x74) = 0;
    FIELD(uint32_t, pictures, 0x70) = 0;
    CALL(Vector_ConstructWithAlloc, pictures + 0x7c, &alloc[0]);
    FIELD(uint32_t, pictures, 0x00) = ADDR(Layout_Vtable);

    ground = self + 0xb4;
    CALL(ImageList_ConstructBase, ground);
    CALL(Vector_Construct, ground + 0x5c);
    FIELD(uint32_t, ground, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, ground, 0x6c) = 0;
    FIELD(uint32_t, ground, 0x78) = 0;
    FIELD(uint32_t, ground, 0x74) = 0;
    FIELD(uint32_t, ground, 0x70) = 0;
    CALL(Vector_ConstructWithAlloc, ground + 0x7c, &alloc[0]);
    FIELD(uint32_t, ground, 0x00) = ADDR(Layout_Vtable);

    fade = self + 0x140;
    CALL(ScreenObject_Construct, fade, 1);
    FIELD(uint32_t, fade, 0x00) = ADDR(TerrainFade_Vtable);
    FIELD(uint8_t *, fade, 0x18) = pictures;
    FIELD(uint8_t, fade, 0x04) = 0;
    FIELD(uint32_t, fade, 0x0c) = 0xf00;
    FIELD(uint32_t, self, 0x160) = 0;
    FIELD(uint32_t, self, 0x15c) = ADDR(LayerRef_Vtable);
    FIELD(uint32_t, self, 0x168) = 0;
    FIELD(uint32_t, self, 0x164) = 0;

    FIELD(uint32_t, self, 0x00) = ADDR(FieldView_Vtable);
    GAME_VAR(uint8_t *, ADDR(FieldView_Instance)) = self;
    FIELD(uint32_t, self, 0x0c) = 0xffffff00;

    field_name = CALL(String_Construct, (uint8_t *)text_b, (const char *)STR(0x5ebb24, "duel/field/field.txt"), &alloc[0]);
    prefix = CALL(String_Construct, (uint8_t *)text_a, (const char *)STR(0x5eb5e0, "Mege/y/"), &alloc[1]);
    CALL(String_Concat, (uint8_t *)path, prefix, field_name);

    vtbl = FIELD(uint32_t *, pictures, 0x00);
    CALL_THIS(vtbl[0], pictures, path[0], path[1], path[2], path[3]);

    CALL(String_Tidy, (uint8_t *)text_a, 1);
    CALL(String_Tidy, (uint8_t *)text_b, 1);

    chinka_name = CALL(String_Construct, (uint8_t *)text_a, (const char *)STR(0x5ebb0c, "duel/effect/chinka.txt"), &alloc[1]);
    prefix2 = CALL(String_Construct, (uint8_t *)text_b, (const char *)STR(0x5eb5e0, "Mege/y/"), &alloc[0]);
    CALL(String_Concat, (uint8_t *)path, prefix2, chinka_name);

    vtbl = FIELD(uint32_t *, self, 0xb4);
    CALL_THIS(vtbl[0], self + 0xb4, path[0], path[1], path[2], path[3]);

    CALL(String_Tidy, (uint8_t *)text_b, 1);
    CALL(String_Tidy, (uint8_t *)text_a, 1);

    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x20) = 0xffffffff;
    FIELD(uint32_t, self, 0x24) = 0;

    return self;
}
