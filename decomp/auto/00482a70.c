#include "../decomp.h"

/* decrements the reference count stored just before a refcounted buffer, freeing it at zero */
static void Ref_DecRef_482a70(uint32_t p) {
    volatile uint8_t *pc;
    uint8_t ch;
    if (p == 0) return;
    pc = (volatile uint8_t *)(p - 1);
    ch = *pc;
    if (ch == 0 || ch == 0xff) {
        CALL_CDECL(0x54a2d0, (uint32_t)pc);
    } else {
        *pc = (uint8_t)(ch - 1);
    }
}

GAME_FN(0x482a70, THISCALL, int32_t, RegKey_QueryValue_482a70,
        (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9))
{
    uint8_t *base = (uint8_t *)guest_frame();
    volatile uint32_t v[4] = {0, 0, 0, 0};
    uint32_t nameArg;
    uint32_t dataPtr;
    uint32_t hKey;
    uint32_t ref;
    int32_t status;

    *(volatile uint32_t *)(base + 0xc) = 4;
    *(volatile uint32_t *)(base + 0x8) = 4;
    *(volatile uint32_t *)(base + 0x10) = (uint32_t)(base - 0x14);

    CALL_THIS(0x448b00, (uint32_t)v, (uint32_t)(base + 0x24));

    CALL_THIS(0x482440, self,
              v[0], v[1], v[2], v[3],
              (uint32_t)(base + 0x10));

    nameArg = *(volatile uint32_t *)(base + 0x38);
    dataPtr = *(volatile uint32_t *)(base + 0x44);
    hKey = *(volatile uint32_t *)(base + 0x10);

    status = (int32_t)CALL_STD(GAME_VAR(uint32_t, 0x5da010),
                               hKey,
                               nameArg ? nameArg : (uint32_t)0x5da40c,
                               0,
                               (uint32_t)(base + 0xc),
                               dataPtr,
                               (uint32_t)(base + 0x8));

    ref = *(volatile uint32_t *)(base + 0x28);
    if (ref != 0) Ref_DecRef_482a70(ref);

    *(volatile uint32_t *)(base + 0x28) = 0;
    *(volatile uint32_t *)(base + 0x2c) = 0;
    *(volatile uint32_t *)(base + 0x30) = 0;

    if (nameArg != 0) Ref_DecRef_482a70(nameArg);

    return status;
}
