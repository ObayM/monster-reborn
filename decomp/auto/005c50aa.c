#include "../decomp.h"

/* CRT free(): releases a block through the small-block heap if it owns it, else HeapFree */
GAME_FN(0x5c50aa, CDECLCALL, uint32_t, CrtFree_5c50aa, (void *p)) {
    uint32_t ebx0, ebp0, edi0;
    __asm__ volatile("" : "=b"(ebx0));
    __asm__ volatile("mov %%ebp, %0" : "=r"(ebp0));
    __asm__ volatile("mov %%fs:0x1ff0, %0\n mov -12(%0), %0" : "=r"(edi0));
    if (p != NULL) {
        uint32_t r, v;
        CALL_CDECL(0x5c646e, 9);
        r = CALL_CDECL(0x5ca2c3, (uint32_t)p, 9);
        if (r != 0) {
            CALL_CDECL(0x5ca2ee, r, (uint32_t)p);
            uint32_t a0 = ORIG_STACK(uint32_t, -8);
            uint32_t a1 = ORIG_STACK(uint32_t, -4);
            v = CALL_CDECL(0x5c64cf, 9, a0, a1);
            ORIG_STACK(uint32_t, -16) = 0x5c50d4;
            ORIG_STACK(uint32_t, -20) = ebp0;
            ORIG_STACK(uint32_t, -40) = ebx0;
            ORIG_STACK(uint32_t, -44) = (uint32_t)p;
            ORIG_STACK(uint32_t, -48) = edi0;
            return v;
        }
        CALL_CDECL(0x5c64cf, 9);
        v = CALL_STD(GAME_VAR(uint32_t, 0x5da168), GAME_VAR(uint32_t, 0xa596fc), 0, (uint32_t)p);
        ORIG_STACK(uint32_t, -16) = 0x5c50f0;
        return v;
    }
    return 0;
}
