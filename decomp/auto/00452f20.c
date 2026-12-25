#include "../decomp.h"

/* constructor: sets up the object's vtables, embedded members, path strings, and virtual list */
GAME_FN(0x452f20, THISCALL, uint32_t, Ctor_452f20, (uint8_t *self, uint8_t *param)) {
    uint8_t *esi;
    uint32_t esi_u;
    uint32_t slot_4c;
    uint8_t alloc2;
    uint32_t tmp1[4];
    uint32_t tmp2[4];
    uint32_t temp[4];
    uint32_t res1, res2;
    uint32_t vt, fn;
    uint16_t word;
    int32_t i, n;

    CALL(sub_45cf80, self, 1);

    FIELD(uint32_t, self, 0x10) = 0;
    esi = self + 0x18;
    esi_u = (uint32_t)(uintptr_t)esi;

    word = *(const uint16_t *)param;
    FIELD(uint16_t, self, 0x14) = word;

    slot_4c = esi_u;
    CALL(sub_549520, esi);

    FIELD(uint32_t, esi, 0x00) = 0x5da504;
    CALL(sub_44c710, esi + 0x5c);

    FIELD(uint32_t, esi, 0x00) = 0x5da4b0;
    FIELD(uint8_t, esi, 0x6c) = 0;
    FIELD(uint32_t, esi, 0x78) = 0;
    FIELD(uint32_t, esi, 0x74) = 0;
    FIELD(uint32_t, esi, 0x70) = 0;

    FIELD(uint8_t, esi, 0x7c) = (uint8_t)slot_4c;
    CALL(RefString_Release, esi + 0x7c, 0);

    FIELD(uint32_t, esi, 0x00) = 0x5da45c;
    FIELD(uint32_t, self, 0x00) = STR(0x5db374, "`0E");

    res1 = CALL(String_Construct, tmp1, (const char *)STR(0x5ebdb0, "duel/chain/disable.txt"), &slot_4c);

    alloc2 = ORIG_STACK(uint8_t, 0x13);
    res2 = CALL(String_Construct, tmp2, (const char *)STR(0x5eb5e0, "Mege/y/"), &alloc2);

    CALL(StrCopyAppend_40eed0, temp, res2, res1);

    vt = FIELD(uint32_t, esi, 0x00);
    fn = *(uint32_t *)(uintptr_t)vt;
    CALL_THIS(fn, esi, temp[0], temp[1], temp[2], temp[3]);

    CALL(RefString_Release, tmp2, 1);
    CALL(RefString_Release, tmp1, 1);

    vt = FIELD(uint32_t, esi, 0x00);
    n = (int32_t)CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 0x24), esi);
    if (n > 0) {
        i = 0;
        do {
            vt = FIELD(uint32_t, esi, 0x00);
            CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 0x08), esi, (uint32_t)i, 0xffffffffu);
            i++;
            vt = FIELD(uint32_t, esi, 0x00);
            n = (int32_t)CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 0x24), esi);
        } while (i < n);
    }

    FIELD(uint32_t, self, 0x0c) = 0x111;
    return esi_u - 0x18;
}
