#include "../types/registry.h"

/* makes a RegKey (its name assigned from the caller's stack arguments, its handle from the last
 * argument), wraps it in a temporary owning ref, pushes a copy of the ref onto registry->keys,
 * then releases the temporary and the name string's refcount */
GAME_FN(0x4822c0, THISCALL, void, Registry_AddKey,
    (uint32_t registry, uint32_t unused1, uint32_t str, uint32_t unused2, uint32_t unused3, uint32_t hkey)) {
    uint32_t ref[4];        /* a temporary SharedRef to the new key, as a circular list of one */
    uint32_t copy[4];       /* the copy of it that is handed to the vector */
    uint32_t key;
    uint32_t refAddr = (uint32_t)(uintptr_t)ref;
    uint32_t copyAddr;

    key = CALL(Mem_Alloc, sizeof(RegKey));
    if (key != 0) {
        FIELD(uint8_t, key, 4) = (uint8_t)hkey;
        CALL(String_Tidy, key + 4, 0);
    }

    ref[0] = ADDR(RegKeyRef_Vtable);
    ref[1] = key;
    ref[2] = refAddr;
    ref[3] = refAddr;

    CALL(String_AssignSub, key + 4, (uint32_t)(uintptr_t)STACK_ARGS(uint32_t, 0), 0, String_NoPosition);

    FIELD(uint32_t, ref[1], 0) = hkey;

    copy[0] = ADDR(RegKeyRef_Vtable);
    copyAddr = (uint32_t)(uintptr_t)copy;
    if (ref[2] != 0) {
        copy[2] = refAddr;
        copy[3] = ref[3];
        FIELD(uint32_t, ref[3], 8) = copyAddr;
        ref[3] = copyAddr;
    } else {
        copy[2] = 0;
        copy[3] = 0;
    }
    copy[1] = ref[1];
    CALL(Vector_PushKeyRef, registry + 0x10, copy[0], copy[1], copy[2], copy[3]);

    ref[0] = ADDR(RegKeyRef_Vtable);
    if (ref[2] != 0) {
        if (ref[2] == refAddr) {
            uint32_t dead = ref[1];
            if (dead != 0) {
                CALL(String_Tidy, dead + 4, 1);
                CALL(Mem_Free, dead);
            }
        } else {
            FIELD(uint32_t, ref[2], 0xc) = ref[3];
            FIELD(uint32_t, ref[3], 8) = ref[2];
        }
        ref[3] = 0;
        ref[2] = 0;
    }
    ref[1] = 0;
    ref[0] = ADDR(BaseRef_Vtable);

    if (str != 0) {
        uint8_t users = FIELD(uint8_t, str, -1);
        if (users != 0 && users != 0xff) {
            FIELD(uint8_t, str, -1) = (uint8_t)(users - 1);
            return;
        }
        CALL(Mem_Free, str - 1);
    }
}
