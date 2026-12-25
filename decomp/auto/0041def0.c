#include "../decomp.h"

/* initializes a ListNode with a null object and no shared reference */
GAME_FN(0x41def0, THISCALL, uint32_t, ListNode_InitDefault_41def0, (uint32_t self)) {
    return CALL(ListNode_Init_41e960, self, 0, 0);
}
