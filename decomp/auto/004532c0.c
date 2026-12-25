#include "../decomp.h"

/* constructor for a duel effect object that loads the shuffle-effect path and initializes its subobjects */
GAME_FN(0x4532c0, THISCALL, uint8_t *, DuelEffectShuffle_Construct, (uint8_t *self, uint32_t arg)) {
    uint32_t s1[4];
    uint32_t s2[4];
    uint32_t out[4];
    uint32_t alloc_slot;
    uint8_t alloc2;
    uint32_t ret1, ret2;
    uint32_t vtable, fn;
    int32_t count, i;
    uint8_t *esi;

    CALL(sub_45cf80, self, 1u);
    FIELD(uint32_t, self, 0x10) = arg;
    FIELD(uint32_t, self, 0x14) = 0;

    esi = self + 0x18;
    alloc_slot = (uint32_t)(uintptr_t)esi;

    CALL(sub_549520, esi);
    FIELD(uint32_t, esi, 0x00) = 0x5da504u;

    CALL(sub_44c710, esi + 0x5c);
    FIELD(uint32_t, esi, 0x00) = 0x5da4b0u;

    FIELD(uint8_t, esi, 0x6c) = 0;
    FIELD(uint32_t, esi, 0x78) = 0;
    FIELD(uint32_t, esi, 0x74) = 0;
    FIELD(uint32_t, esi, 0x70) = 0;

    FIELD(uint8_t, esi, 0x7c) = (uint8_t)alloc_slot;
    CALL(RefString_Release, esi + 0x7c, 0u);

    FIELD(uint32_t, esi, 0x00) = 0x5da45cu;
    FIELD(uint32_t, self, 0x00) = 0x5db384u;

    ret1 = CALL(String_Construct, (uint8_t *)s1, (const char *)STR(0x5ebdc8, "duel/effect/shuffle.txt"), (uint8_t *)&alloc_slot);

    alloc2 = ORIG_STACK(uint8_t, 0x13);
    ret2 = CALL(String_Construct, (uint8_t *)s2, (const char *)STR(0x5eb5e0, "Mege/y/"), (uint8_t *)&alloc2);

    CALL(StrCopyAppend_40eed0, (uint8_t *)out, ret2, ret1);

    vtable = FIELD(uint32_t, esi, 0x00);
    fn = *(uint32_t *)(uintptr_t)vtable;
    CALL_THIS(fn, esi, out[0], out[1], out[2], out[3]);

    CALL(RefString_Release, (uint8_t *)s2, 1u);
    CALL(RefString_Release, (uint8_t *)s1, 1u);

    vtable = FIELD(uint32_t, esi, 0x00);
    fn = *(uint32_t *)(uintptr_t)(vtable + 0x24);
    count = (int32_t)CALL_THIS(fn, esi);

    if (count > 0) {
        i = 0;
        do {
            vtable = FIELD(uint32_t, esi, 0x00);
            fn = *(uint32_t *)(uintptr_t)(vtable + 0x08);
            CALL_THIS(fn, esi, (uint32_t)i, 0xffffffffu);

            vtable = FIELD(uint32_t, esi, 0x00);
            fn = *(uint32_t *)(uintptr_t)(vtable + 0x24);
            i++;
            count = (int32_t)CALL_THIS(fn, esi);
        } while (i < count);
    }

    FIELD(uint32_t, self, 0x0c) = 0x700u;
    return self;
}
