#include "../decomp.h"

static uint8_t ReadU8_461780(uint32_t addr) {
    return FIELD(uint8_t, (uint8_t *)addr, 0);
}

static uint32_t ReadU32_461780(uint32_t addr) {
    return FIELD(uint32_t, (uint8_t *)addr, 0);
}

static void WriteU32_461780(uint32_t addr, uint32_t value) {
    FIELD(uint32_t, (uint8_t *)addr, 0) = value;
}

/* Selects a nearby entry from a flagged slot, centers it, and calls the placement helper. */
GAME_FN(0x461780, THISCALL, void, sub_461780, (uint8_t *self)) {
    uint32_t local0, local4, local8;
    uint32_t start;

    start = FIELD(uint32_t, self, 0xe0);
    if (start != 0) {
        uint32_t end;
        end = FIELD(uint32_t, self, 0xe4);
        if (((end - start) & 0xfffffff0u) != 0) {
            uint32_t cur;
            cur = start;
            if (cur != end) {
                for (;;) {
                    uint32_t ptr, obj, flag;
                    ptr = ReadU32_461780(cur + 4);
                    obj = ReadU32_461780(ptr);
                    flag = ReadU8_461780(obj + 0xbc);
                    if (flag != 0) {
                        if (cur == start) {
                            uint32_t p, chosen, ret, vt, method;
                            uint32_t o1, baseX, x, o2, baseY, y;

                            p = ReadU32_461780(end - 0xc);
                            chosen = ReadU32_461780(p);
                            ret = CALL(sub_417f40, chosen + 0x10, 0);
                            vt = ReadU32_461780(ret);
                            method = ReadU32_461780(vt + 0x38);
                            CALL_THIS(method, ret, (uint32_t)&local4, (uint32_t)&local0);

                            o1 = local4;
                            baseX = ReadU32_461780(chosen + 0xac);
                            x = baseX + (uint32_t)((int32_t)o1 / 2);
                            o2 = local0;
                            baseY = ReadU32_461780(chosen + 0xb4);
                            y = baseY + (uint32_t)((int32_t)o2 / 2);

                            CALL(sub_47fcb0, GAME_VAR(uint32_t, Pointer_Object), x, y);
                            return;
                        } else {
                            uint32_t p, chosen, ret, vt, method;
                            uint32_t o1, baseX, x, o2, baseY, y;

                            p = ReadU32_461780(cur - 0xc);
                            chosen = ReadU32_461780(p);
                            ret = CALL(sub_417f40, chosen + 0x10, 0);
                            vt = ReadU32_461780(ret);
                            method = ReadU32_461780(vt + 0x38);
                            CALL_THIS(method, ret, (uint32_t)&local0, (uint32_t)&local4);

                            o1 = local0;
                            baseX = ReadU32_461780(chosen + 0xac);
                            x = baseX + (uint32_t)((int32_t)o1 / 2);
                            o2 = local4;
                            baseY = ReadU32_461780(chosen + 0xb4);
                            y = baseY + (uint32_t)((int32_t)o2 / 2);

                            CALL(sub_47fcb0, GAME_VAR(uint32_t, Pointer_Object), x, y);
                            return;
                        }
                    }
                    cur += 0x10u;
                    if (cur == end) {
                        break;
                    }
                }
            }

            {
                uint32_t p = ReadU32_461780(start + 4);
                uint32_t obj, obj60, vt, method0;
                uint32_t subobj, idx, vtSub, methodSub;
                uint32_t arr, idx2, base, idx3, p2, vt2, method2;
                uint32_t o1, baseX, x, baseY, o2, y;

                local0 = 0;
                obj = ReadU32_461780(p);
                obj60 = ReadU32_461780(obj + 0x60);
                vt = ReadU32_461780(obj60);
                method0 = ReadU32_461780(vt);
                subobj = obj + 0x10;
                CALL_THIS(method0, obj60, (uint32_t)&local0);

                idx = local0;
                vtSub = ReadU32_461780(subobj);
                methodSub = ReadU32_461780(vtSub + 8);
                CALL_THIS(methodSub, subobj, idx, 0xffffffffu);

                arr = ReadU32_461780(subobj + 0x28);
                idx2 = local0;
                WriteU32_461780(arr + idx2 * 4u, 0);

                base = ReadU32_461780(subobj + 0x60);
                idx3 = local0;
                p2 = ReadU32_461780(base + idx3 * 8u + 4u);
                vt2 = ReadU32_461780(p2);
                method2 = ReadU32_461780(vt2 + 0x38);
                CALL_THIS(method2, p2, (uint32_t)&local4, (uint32_t)&local8);

                o1 = local4;
                baseX = ReadU32_461780(obj + 0xac);
                x = baseX + (uint32_t)((int32_t)o1 / 2);
                baseY = ReadU32_461780(obj + 0xb4);
                o2 = local8;
                y = baseY + (uint32_t)((int32_t)o2 / 2);

                CALL(sub_47fcb0, GAME_VAR(uint32_t, Pointer_Object), x, y);
            }
        }
    }
}
