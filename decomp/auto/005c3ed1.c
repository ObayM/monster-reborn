#include "../decomp.h"

/* MSVC exception funclet: this code is entered without a stack frame of its own, EBP still
   holds the enclosing function's frame pointer, so the guard flag and arguments are reached
   through it. Calls the shared helper only while the enclosing __try guard flag is clear. */
GAME_FN(0x5c3ed1, CDECLCALL, void, sub_5c3ed1, (void)) {
    uint32_t *frame;
    __asm__ volatile ("movl %%ebp, %0" : "=r"(frame));
    if (frame[-8] == 0) {  /* [ebp-0x20] */
        /* pushes [ebp+0x18], [ebp-0x1c], [ebp+0xc], [ebp+8] */
        CALL_STD(0x5c3cad, frame[2], frame[3], frame[-7], frame[6]);
    }
}
