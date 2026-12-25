#include "../decomp.h"

/* builds a heap object (flag byte + substring) wrapped in a temporary circular-list ref, passes it to Vector_PushKeyRef on this+0x10, then releases it and the string arg's refcount */
GAME_FN(0x4822c0, THISCALL, void, Registry_AddKey, (uint32_t self, uint32_t p1, uint32_t str, uint32_t p3, uint32_t p4, uint32_t p5)) {
    uint32_t node[4];
    uint32_t t[4];
    uint32_t obj;
    uint32_t nodeAddr = (uint32_t)(uintptr_t)node;

    obj = CALL(Mem_Alloc, 0x14);
    if (obj != 0) {
        FIELD(uint8_t, obj, 4) = (uint8_t)p5;
        CALL(String_Tidy, obj + 4, 0);
    }

    node[0] = STR(0x5dbb3c, "@-H");
    node[1] = obj;
    node[2] = nodeAddr;
    node[3] = nodeAddr;

    CALL(String_AssignSub, obj + 4, (uint32_t)(uintptr_t)STACK_ARGS(uint32_t, 0), 0, String_NoPosition);

    FIELD(uint32_t, node[1], 0) = p5;

    t[0] = STR(0x5dbb3c, "@-H");
    p5 = (uint32_t)(uintptr_t)t;
    if (node[2] != 0) {
        t[2] = nodeAddr;
        t[3] = node[3];
        FIELD(uint32_t, node[3], 8) = (uint32_t)(uintptr_t)t;
        node[3] = (uint32_t)(uintptr_t)t;
    } else {
        t[2] = 0;
        t[3] = 0;
    }
    t[1] = node[1];
    CALL(Vector_PushKeyRef, self + 0x10, t[0], t[1], t[2], t[3]);

    node[0] = STR(0x5dbb3c, "@-H");
    if (node[2] != 0) {
        if (node[2] == nodeAddr) {
            uint32_t o = node[1];
            if (o != 0) {
                CALL(String_Tidy, o + 4, 1);
                CALL(Mem_Free, o);
            }
        } else {
            FIELD(uint32_t, node[2], 0xc) = node[3];
            FIELD(uint32_t, node[3], 8) = node[2];
        }
        node[3] = 0;
        node[2] = 0;
    }
    node[1] = 0;
    node[0] = ADDR(SharedRef_BaseVtable);

    if (str != 0) {
        uint8_t c = FIELD(uint8_t, str, -1);
        if (c != 0 && c != 0xff) {
            FIELD(uint8_t, str, -1) = (uint8_t)(c - 1);
            return;
        }
        CALL(Mem_Free, str - 1);
    }
}
