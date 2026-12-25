#include "../decomp.h"

/* initializes a ListNode with a null object and no shared reference */
GAME_FN(0x55d4e0, THISCALL, uint32_t, ListNode_InitDefault_55d4e0, (uint32_t self)) {
    return CALL(SharedRef_Init_480180, self, 0, 0);
}
