#include "../decomp.h"

/* destructor: tears down the 0x14/0x24/0x50 members, clears the list at +0x18, and releases the shared ref at +0x08 */
GAME_FN(0x443550, THISCALL, void, NetPeer_Destruct, (uint32_t *self)) {
    uint32_t tmp = 0;
    uint32_t *sub = self + 2;
    uint32_t *head;
    uint32_t *node;

    self[0] = STR(0x5daf30, "05D");
    CALL(NetPeer_Reset, self);
    CALL(Com_ReleaseThread);
    CALL(Array_DestructEach, (uint32_t)(self + 0x14), 0x10, 2, AT_RefString_Tidy);
    CALL(Lockable_Destruct, self + 9);

    head = (uint32_t *)self[7];
    node = (uint32_t *)*head;
    while (node != head) {
        uint32_t *next = (uint32_t *)*node;
        CALL(List_ErasePacket, self + 6, &tmp, node);
        node = next;
    }
    CALL(Mem_Free, self[7]);
    self[7] = 0;
    self[8] = 0;

    sub[0] = STR(0x5daf34, "pCD");
    if (sub[2] != 0) {
        if ((uint32_t *)sub[2] == sub) {
            uint32_t *obj = (uint32_t *)sub[1];
            if (obj != NULL) {
                CALL_THIS(*(uint32_t *)*obj, obj, 1);
            }
        } else {
            FIELD(uint32_t, (void *)sub[2], 0xc) = sub[3];
            FIELD(uint32_t, (void *)sub[3], 8) = sub[2];
        }
        sub[3] = 0;
        sub[2] = 0;
    }
    sub[1] = 0;
    sub[0] = ADDR(SharedRef_BaseVtable);
}
