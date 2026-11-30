#include "../decomp.h"

/* prologue-less fragment: if the dword at caller_ebp-0x1c is zero, forward four words
   from the caller's frame to the stdcall helper at 0x5c3cad */
GAME_FN(0x5c3c95, CDECLCALL, void, sub_5c3c95, (void)) {
    uintptr_t ebp = (uintptr_t)__builtin_frame_address(1);   /* caller's EBP; this function establishes no frame */
    if (*(int32_t *)(ebp - 0x1c) == 0) {
        CALL_STD(0x5c3cad,
                 *(uint32_t *)(ebp + 0x08),
                 *(uint32_t *)(ebp + 0x0c),
                 *(uint32_t *)(ebp + 0x10),
                 *(uint32_t *)(ebp + 0x14));
    }
}
