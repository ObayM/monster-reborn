#include "../decomp.h"

/* forwarder that invokes FUN_0054da70 on the global object at 0xa52ea0 with two zero arguments */
GAME_FN(0x54d720, CDECLCALL, uint32_t, sub_54d720, (void)) {
    return CALL(ListNode_Init_54da70, (void *)0xa52ea0, 0, 0);
}
