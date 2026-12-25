#include "../decomp.h"

/* constructs a 0x70-byte object with virtual bases (allocated via new_54a1d0), initializes a shared singleton at 0x5f6d64 on first use, returns the adjusted virtual-base pointer */
GAME_FN(0x490550, CDECLCALL, uint32_t, sub_490550, (void)) {
    volatile uint32_t stack_pad = 0;
    uint8_t junk = 0;
    uint32_t esi = CALL(new_54a1d0, 0x70);
    if (esi == 0) {
        return 0;
    }
    uint32_t edi;
    uint32_t ecx, eax, edx;

    FIELD(uint32_t, esi, 0x10) = 0x5dbf1c;
    FIELD(uint32_t, esi, 0x6c) = STR(0x5dbed0, "$<\\");
    CALL(Thread_Init, esi);
    edi = esi + 0x20;
    FIELD(uint32_t, edi, 0x4) = 0;
    FIELD(uint32_t, edi, 0) = 0x5dbe40;
    FIELD(uint32_t, edi, 0xc) = 0;
    FIELD(uint32_t, edi, 0x8) = 0;
    FIELD(uint8_t, esi, 0x34) = junk;
    CALL(RefString_Release, esi + 0x34, 0);
    ecx = FIELD(uint32_t, esi, 0x10);
    FIELD(uint32_t, esi, 0) = 0x5dbea4;
    edx = FIELD(uint32_t, ecx, 0x4);
    FIELD(uint32_t, edx + esi, 0x10) = STR(0x5dbe58, " \nI");
    eax = FIELD(uint32_t, FIELD(uint32_t, esi, 0x10), 0x4);
    FIELD(uint32_t, eax + esi, 0xc) = eax - 0x5c;

    eax = GAME_VAR(uint32_t, 0x5f6d68);
    GAME_VAR(uint32_t, 0x5f6d68) = eax + 1;
    if (eax == 0) {
        if (GAME_VAR(uint8_t, 0x5f6d60) == 0) {
            GAME_VAR(uint8_t, 0x5f6d60) = 0;
            GAME_VAR(uint32_t, 0x5f6d64) = 0;
        } else {
            uint32_t p = CALL(sub_40f060, 0x5f6d60);
            if (p != 0) {
                uint32_t vt = FIELD(uint32_t, p, 0);
                CALL_THIS(FIELD(uint32_t, vt, 4), p, 1);
            }
        }
        eax = CALL(new_54a1d0, 0x18);
        if (eax != 0) {
            eax = CALL(sub_4a6a50, eax);
        } else {
            eax = 0;
        }
        GAME_VAR(uint32_t, 0x5f6d64) = eax;
        GAME_VAR(uint8_t, 0x5f6d60) = 1;
    }
    (void)stack_pad;
    eax = GAME_VAR(uint32_t, 0x5f6d64);
    FIELD(uint8_t, esi, 0x16) = 0;
    FIELD(uint32_t, esi, 0x48) = eax;
    FIELD(uint8_t, esi, 0x15) = 1;
    FIELD(uint32_t, esi, 0x54) = 0;
    FIELD(uint32_t, esi, 0x50) = 0;
    FIELD(uint32_t, esi, 0x58) = 0;
    FIELD(uint32_t, esi, 0x4c) = 4;
    FIELD(uint32_t, esi, 0x30) = 0;
    FIELD(uint32_t, esi, 0x5c) = 0;
    FIELD(uint8_t, esi, 0x17) = 0;
    FIELD(uint32_t, esi, 0x64) = 0xfffffffe;
    FIELD(uint32_t, esi, 0x18) = 0;
    edx = FIELD(uint32_t, edi, 0);
    CALL_THIS(FIELD(uint32_t, edx, 4), edi);
    eax = CALL(new_54a1d0, 4);
    if (eax != 0) {
        FIELD(uint32_t, eax, 0) = 0x5dbe48;
    } else {
        eax = 0;
    }
    FIELD(uint32_t, edi, 0x4) = eax;
    FIELD(uint32_t, edi, 0xc) = edi;
    FIELD(uint32_t, edi, 0x8) = edi;
    FIELD(uint32_t, esi, 0x1c) = 0;
    FIELD(uint32_t, esi, 0x44) = 0;
    eax = FIELD(uint32_t, esi, 0x10);
    ecx = FIELD(uint32_t, eax, 0x4);
    return ecx + esi + 0x10;
}
