#include "../decomp.h"

/* CRT CPU feature detection: caches 1 (no CPUID), 2 (no MMX), 3 (MMX), 4 (MMX+CMOV) in 0x5f351c */
GAME_FN(0x496560, CDECLCALL, uint32_t, CRT_CpuFeatureInit_496560, (void)) {
    uint32_t val = GAME_VAR(uint32_t, 0x5f351c);
    if (val == 0) {
        uint32_t before, after;
        __asm__ volatile(
            "pushfl\n\t"
            "popl %0\n\t"
            "movl %0, %1\n\t"
            "xorl $0x200000, %0\n\t"
            "pushl %0\n\t"
            "popfl\n\t"
            "pushfl\n\t"
            "popl %0\n\t"
            : "=&r"(after), "=&r"(before) : : "cc", "memory");
        if (after == before) {
            val = 1;
        } else {
            uint32_t a = 1, b, c, d;
            __asm__ volatile("cpuid" : "+a"(a), "=b"(b), "=c"(c), "=d"(d));
            if ((d & 0x800000) == 0) {
                val = 2;
            } else {
                val = ((d & 0x8000) != 0) + 3;
            }
        }
        GAME_VAR(uint32_t, 0x5f351c) = val;
    }
    return val;
}
