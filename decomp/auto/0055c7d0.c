#include "../decomp.h"

/* step the state machine and invoke the per-frame callbacks */
static uint32_t VtEntry(uint8_t *obj, uint32_t off) {
    uint32_t vt = FIELD(uint32_t, obj, 0);
    return FIELD(uint32_t, (uint8_t *)(uint32_t)vt, off);
}

GAME_FN(0x55c7d0, THISCALL, uint32_t, SceneStack_Update, (uint8_t *self, uint32_t param_2)) {
    uint32_t local20[5] = {0};
    uint32_t local10[4] = {0};

    for (;;) {
        uint32_t s = FIELD(uint32_t, self, 0x14);
        FIELD(uint32_t, self, 0x14) = 0;
        uint32_t e = s - 1;

        if (e <= 4) {
            switch (e) {
            case 0: {
                CALL_THIS(VtEntry(self + 0x1c, 4), self + 0x1c);
                uint32_t arg = FIELD(uint32_t, self, 0x18);
                CALL_THIS(VtEntry(self, 0x34), self, arg);
                break;
            }
            case 1: {
                CALL_THIS(VtEntry(self + 0x1c, 4), self + 0x1c);
                CALL(SceneRef_Construct, local20, 0, 0);
                uint32_t t = FIELD(uint32_t, self, 0x2c);
                FIELD(uint32_t, local20, 0x10) = t;
                CALL(Deque_PushBack, self + 0x30, local20);
                uint32_t arg = FIELD(uint32_t, self, 0x18);
                CALL_THIS(VtEntry(self, 0x34), self, arg);
                FIELD(uint32_t, local20, 0) = STR(0x5da678, "@'A");
                CALL(SharedRef_ReleaseScene, local20);
                FIELD(uint32_t, local20, 0) = ADDR(SharedRef_BaseVtable);
                break;
            }
            case 2: {
                CALL(Deque_PushBack, self + 0x30, self + 0x1c);
                uint32_t arg = FIELD(uint32_t, self, 0x18);
                CALL_THIS(VtEntry(self, 0x34), self, arg);
                break;
            }
            case 3: {
                CALL_THIS(VtEntry(self + 0x1c, 4), self + 0x1c);
                uint32_t c59 = FIELD(uint32_t, self, 0x5c);
                uint32_t ebp = FIELD(uint32_t, self, 0x2c);
                if (c59 != 0) {
                    local10[0] = FIELD(uint32_t, self, 0x44);
                    local10[1] = FIELD(uint32_t, self, 0x48);
                    local10[2] = FIELD(uint32_t, self, 0x4c);
                    local10[3] = FIELD(uint32_t, self, 0x50);
                    CALL(Deque_Seek, local10, 0xffffffff);
                    uint32_t v = local10[2];
                    CALL(SharedRef_Assign, self + 0x1c, v);
                    uint32_t t = FIELD(uint32_t, (uint8_t *)(uint32_t)v, 0x10);
                    FIELD(uint32_t, self, 0x2c) = t;
                    if (FIELD(uint32_t, self, 0x4c) == FIELD(uint32_t, self, 0x44)) {
                        CALL(Deque_DropBackBlock, self + 0x30);
                    }
                    if (FIELD(uint32_t, self, 0x5c) != 0) {
                        uint32_t nv = FIELD(uint32_t, self, 0x4c) - 0x14;
                        FIELD(uint32_t, self, 0x4c) = nv;
                        CALL(SceneRef_Delete, nv, 0);
                    }
                    uint32_t c = FIELD(uint32_t, self, 0x5c) - 1;
                    FIELD(uint32_t, self, 0x5c) = c;
                    if (c == 0) {
                        CALL(Deque_DropBackBlock, self + 0x30);
                    }
                    uint32_t o2 = FIELD(uint32_t, self, 0x20);
                    if (o2 == 0) {
                        uint32_t a = FIELD(uint32_t, self, 0x2c);
                        CALL_THIS(VtEntry(self, 0x34), self, a);
                        uint32_t o2b = FIELD(uint32_t, self, 0x20);
                        if (o2b != 0) {
                            CALL_THIS(VtEntry((uint8_t *)(uint32_t)o2b, 0x10), (uint8_t *)(uint32_t)o2b, ebp);
                        }
                    } else {
                        CALL_THIS(VtEntry((uint8_t *)(uint32_t)o2, 0x10), (uint8_t *)(uint32_t)o2, ebp);
                    }
                }
                break;
            }
            case 4:
                return 1;
            }
        }

        uint32_t o2 = FIELD(uint32_t, self, 0x20);
        if (o2 != 0) {
            CALL_THIS(VtEntry((uint8_t *)(uint32_t)o2, 0), (uint8_t *)(uint32_t)o2, param_2);
        }

        if (FIELD(uint32_t, self, 0x14) == 0) {
            return 0;
        }
    }
}
