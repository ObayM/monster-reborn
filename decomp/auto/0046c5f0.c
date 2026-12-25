#include "../decomp.h"

/* constructs and initializes the game's large global object graph */
GAME_FN(0x46c5f0, THISCALL, uint32_t, sub_46c5f0, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x0000) = 0x5db840u;

    GAME_VAR(uint32_t, 0x5f33a8) = 0u;
    GAME_VAR(uint8_t, 0x5f33ae) = 0u;
    GAME_VAR(uint8_t, 0x5f33ad) = 0u;

    CALL(VectorDtorIterator_5c3c2d, self + 0x4558, 0xd8u, 0x0au, AT_Obj_Destroy_463a40);
    CALL(VectorDtorIterator_5c3c2d, self + 0x3ce8, 0xd8u, 0x0au, AT_Obj_Destroy_463a40);

    FIELD(uint32_t, self, 0x3c0c) = 0x5db800u;
    {
        uint32_t count = GAME_VAR(uint32_t, 0x5f33a4) - 1u;
        GAME_VAR(uint32_t, 0x5f33a4) = count;
        if (count == 0u) {
            uint32_t obj = GAME_VAR(uint32_t, 0x5f3380);
            if (obj != 0u) {
                uint32_t vt = FIELD(uint32_t, (void *)(uintptr_t)obj, 0x00);
                CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vt, 0x34), (void *)(uintptr_t)obj, 1u);
                GAME_VAR(uint32_t, 0x5f3380) = 0u;
            }
        }
    }
    CALL(sub_4a9db0, self + 0x3c1c);
    CALL(sub_45cfe0, self + 0x3c0c);

    FIELD(uint32_t, self, 0x3b34) = 0x5db800u;
    {
        uint32_t count = GAME_VAR(uint32_t, 0x5f33a4) - 1u;
        GAME_VAR(uint32_t, 0x5f33a4) = count;
        if (count == 0u) {
            uint32_t obj = GAME_VAR(uint32_t, 0x5f3380);
            if (obj != 0u) {
                uint32_t vt = FIELD(uint32_t, (void *)(uintptr_t)obj, 0x00);
                CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vt, 0x34), (void *)(uintptr_t)obj, 1u);
                GAME_VAR(uint32_t, 0x5f3380) = 0u;
            }
        }
    }
    CALL(sub_4a9db0, self + 0x3b44);
    CALL(sub_45cfe0, self + 0x3b34);

    CALL(VectorDtorIterator_5c3c2d, self + 0x32c4, 0xd8u, 0xau, AT_Obj_Destroy_463a40);
    CALL(VectorDtorIterator_5c3c2d, self + 0x2a54, 0xd8u, 0xau, AT_Obj_Destroy_463a40);
    CALL(VectorDtorIterator_5c3c2d, self + 0x21e4, 0xd8u, 0xau, AT_Obj_Destroy_463a40);
    CALL(VectorDtorIterator_5c3c2d, self + 0x1974, 0xd8u, 0xau, AT_Obj_Destroy_463a40);
    CALL(VectorDtorIterator_5c3c2d, self + 0x1104, 0xd8u, 0xau, AT_Obj_Destroy_463a40);
    CALL(VectorDtorIterator_5c3c2d, self + 0x086c, 0xdcu, 0xau, 0x41aad0u);
    CALL(VectorDtorIterator_5c3c2d, self + 0x022c, 0xc8u, 0x8u, 0x448080u);

    CALL(sub_4a9db0, self + 0x01a8);

    {
        uint32_t p = FIELD(uint32_t, self, 0x019c);
        if (p != 0u) {
            uint8_t *meta = (uint8_t *)(uintptr_t)(p - 1u);
            uint8_t c = *meta;
            if (c == 0u || c == 0xffu) {
                CALL(sub_54a2d0, meta);
            } else {
                *meta = (uint8_t)(c - 1u);
            }
        }
    }
    FIELD(uint32_t, self, 0x019c) = 0u;
    FIELD(uint32_t, self, 0x01a0) = 0u;
    FIELD(uint32_t, self, 0x01a4) = 0u;

    FIELD(uint32_t, self, 0x011c) = 0x5da4b0u;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x011c, 0x7fffffffu);
    CALL(Vec_ClearOwned, self + 0x0178);
    CALL(OwnVec_Clear, self + 0x0178);
    CALL(sub_549630, self + 0x011c);

    CALL(RefString_Release, self + 0x00f0, 1u);

    FIELD(uint32_t, self, 0x0074) = 0x5da4b0u;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x0074, 0x7fffffffu);
    CALL(Vec_ClearOwned, self + 0x00d0);
    CALL(OwnVec_Clear, self + 0x00d0);
    CALL(sub_549630, self + 0x0074);

    FIELD(uint32_t, self, 0x0010) = 0x5daa98u;
    FIELD(uint32_t, self, 0x0014) = 0x5daa58u;

    {
        uint32_t next = FIELD(uint32_t, self, 0x001c);
        if (next != 0u) {
            if (next == (uint32_t)(uintptr_t)(self + 0x0014)) {
                uint32_t obj = FIELD(uint32_t, self, 0x0018);
                if (obj != 0u) {
                    uint32_t vt = FIELD(uint32_t, (void *)(uintptr_t)obj, 0x00);
                    CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vt, 0x24), (void *)(uintptr_t)obj, 1u);
                }
            } else {
                uint32_t prev = FIELD(uint32_t, self, 0x0020);
                FIELD(uint32_t, (void *)(uintptr_t)next, 0x0c) = prev;
                uint32_t prev2 = FIELD(uint32_t, self, 0x0020);
                uint32_t next2 = FIELD(uint32_t, self, 0x001c);
                FIELD(uint32_t, (void *)(uintptr_t)prev2, 0x08) = next2;
            }
            FIELD(uint32_t, self, 0x0020) = 0u;
            FIELD(uint32_t, self, 0x001c) = 0u;
        }
    }

    FIELD(uint32_t, self, 0x0018) = 0u;
    FIELD(uint32_t, self, 0x0014) = 0x5da448u;
    return CALL(sub_45cfe0, self);
}
