#include "../decomp.h"

/* constructor for the object at self, setting up its vtables, strings and initial sprite entry */
GAME_FN(0x4771a0, THISCALL, uint8_t *, sub_4771a0, (uint8_t *self)) {
    uint8_t *edi = self + 0x14;
    uint8_t *ebp_obj = self + 0xa0;
    uint32_t str1[4];
    uint32_t str2[4];
    uint32_t tmp[4];

    CALL_THIS(0x45cf80, self, 1);

    CALL_THIS(0x549520, edi);
    FIELD(uint32_t, edi, 0x00) = 0x5da504;

    CALL_THIS(0x44c710, edi + 0x5c);
    FIELD(uint32_t, edi, 0x00) = 0x5da4b0;
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;

    uint8_t alloc1 = ORIG_STACK(uint8_t, 0x12);
    FIELD(uint8_t, edi, 0x7c) = alloc1;
    CALL_THIS(0x402850, edi + 0x7c, 0);

    FIELD(uint32_t, edi, 0x00) = 0x5da45c;

    CALL_THIS(0x4a9cc0, ebp_obj);

    FIELD(uint32_t, self, 0x130) = 0;
    FIELD(uint8_t, self, 0x148) = 1;
    FIELD(uint32_t, self, 0x00) = 0x5db998;
    FIELD(uint32_t, self, 0x10) = (uint32_t)self;

    uint8_t *res1 = (uint8_t *)CALL_THIS(0x40e960, (uint8_t *)str1, (const char *)0x5ec67c, &alloc1);

    uint8_t alloc2 = ORIG_STACK(uint8_t, 0x13);
    uint8_t *res2 = (uint8_t *)CALL_THIS(0x40e960, (uint8_t *)str2, (const char *)0x5eb5e0, &alloc2);

    CALL_CDECL(0x40eed0, (uint8_t *)tmp, (uint8_t *)res2, (uint32_t *)res1);

    CALL_THIS(((uint32_t *)*(uint32_t *)edi)[0], edi, tmp[0], tmp[1], tmp[2], tmp[3]);

    CALL_THIS(0x402850, (uint8_t *)str2, 1);
    CALL_THIS(0x402850, (uint8_t *)str1, 1);

    {
        uint32_t vt_ebp = FIELD(uint32_t, ebp_obj, 0x00);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vt_ebp, 0x68), ebp_obj, 3, 800, 0);
    }

    {
        uint8_t *obj2 = (uint8_t *)FIELD(uint32_t, edi, 0x50);
        uint32_t idx = 0;
        uint32_t vt2 = FIELD(uint32_t, obj2, 0x00);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vt2, 0x00), obj2, &idx);

        uint32_t vt_edi = FIELD(uint32_t, edi, 0x00);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vt_edi, 0x08), edi, idx, 0xffffffff);

        uint32_t *arr = (uint32_t *)FIELD(uint32_t, edi, 0x28);
        arr[idx] = 0;

        uint32_t base = FIELD(uint32_t, edi, 0x60);
        uint32_t sprite = FIELD(uint32_t, (uint8_t *)base, idx * 8 + 4);
        CALL_THIS(0x520b90, ebp_obj, sprite, 0, 0, 0x80, 0x10000, 0, 0, 0);
    }

    FIELD(uint8_t, self, 0x04) = 0;
    return self;
}
