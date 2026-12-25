#include "../decomp.h"

typedef struct { uint32_t vtbl; uint32_t ptr; uint8_t flag; } Holder_465610;

static int ListCount_465610(uint32_t l) {
    int b = FIELD(int, l, 4);
    if (b == 0) return 0;
    return (FIELD(int, l, 8) - b) >> 4;
}

static int Key_465610(int kind, uint32_t v) {
    uint32_t addr;
    switch (kind) {
    case 1: addr = AT_Card_SortRank; break;
    case 2: addr = AT_Card_Attack; break;
    case 3: addr = AT_Card_Defense; break;
    case 4: addr = AT_Card_Type; break;
    case 5: addr = AT_Card_Attribute; break;
    case 6: addr = AT_Card_Level; break;
    case 7: addr = AT_Card_Frame; break;
    case 8: addr = AT_Card_SpellIcon; break;
    default: return 0;
    }
    return (int)(CALL_CDECL(addr, v) & 0xffff);
}

/* sorts/re-orders a list of 12-byte entries and writes them back, then updates linked records */
GAME_FN(0x465610, THISCALL, void, DeckTable_SortList, (uint32_t self, int32_t a2, uint32_t a3, int32_t a4, int32_t a5, int32_t a6, int32_t a7, uint32_t a8)) {
    Holder_465610 o1, o2;
    uint32_t cmp = 0;
    uint32_t list;
    uint32_t savedPtr;
    int i, cnt;

    o1.vtbl = ADDR(AutoArray_Vtable);
    o1.ptr = 0;
    o1.flag = 0;

    if (a4 == 0) list = (uint32_t)(a2 + 0xb) * 16 + self;
    else if (a4 == 1) list = (uint32_t)(a2 + 7) * 16 + self;
    else list = (uint32_t)a4;

    if ((a8 & 0xff) != 0 && FIELD(uint32_t, list, 4) != 0 &&
        (int32_t)((FIELD(uint32_t, list, 8) - FIELD(uint32_t, list, 4)) & 0xfffffff0u) > 0) {
        uint32_t e0 = FIELD(uint32_t, FIELD(uint32_t, list, 4), 4);
        FIELD(uint32_t, e0, 8) = 0;
        i = 1;
        for (;;) {
            uint32_t b = FIELD(uint32_t, list, 4);
            uint32_t prev, cur;
            if (b == 0) cnt = 0; else cnt = (int)(FIELD(uint32_t, list, 8) - b) >> 4;
            if (i >= cnt) break;
            prev = FIELD(uint32_t, b, i * 16 - 12);
            cur = FIELD(uint32_t, b, i * 16 + 4);
            i++;
            FIELD(uint32_t, cur, 8) = FIELD(uint32_t, prev, 8) + FIELD(uint32_t, prev, 4);
        }
    }

    if (FIELD(uint32_t, list, 4) != 0) {
        uint32_t n = (uint32_t)((int)(FIELD(uint32_t, list, 8) - FIELD(uint32_t, list, 4)) >> 4);
        if (n > 1) {
            uint32_t p = CALL(Mem_Alloc, n * 12);
            if (p != 0) {
                CALL(Array_CallEach, p, 0xc, n, AT_CardEntry_Construct);
            } else {
                p = 0;
            }
            o2.vtbl = ADDR(AutoArray_Vtable);
            o2.ptr = p;
            o2.flag = 1;
            CALL(OwnedArray_MoveFrom, (uint32_t)&o1, (uint32_t)&o2);
            o2.vtbl = ADDR(AutoArray_Vtable);
            CALL(AutoArray_Free, (uint32_t)&o2);

            savedPtr = o1.ptr;
            {
                int idx = 0, off12 = 0, off16 = 0;
                for (;;) {
                    uint32_t b = FIELD(uint32_t, list, 4);
                    uint32_t src, dst;
                    if (b == 0) cnt = 0; else cnt = (int)(FIELD(uint32_t, list, 8) - b) >> 4;
                    if (idx >= cnt) break;
                    src = FIELD(uint32_t, b, off16 + 4);
                    dst = savedPtr + off12;
                    idx++;
                    off16 += 0x10;
                    off12 += 0xc;
                    FIELD(uint32_t, dst, 0) = FIELD(uint32_t, src, 0);
                    FIELD(uint32_t, dst, 4) = FIELD(uint32_t, src, 4);
                    FIELD(uint32_t, dst, 8) = FIELD(uint32_t, src, 8);
                    savedPtr = o1.ptr;
                }
                savedPtr = o1.ptr;
            }
            /* local_28 is the pointer value at this time */
            {
                uint32_t local28 = o1.ptr;
                int prevIdx = 0;
                int ebx;
                if (a5 == -2) {
                    int si = 1;
                    CALL_THIS(AT_Sort_GetComparer, self, FIELD(uint32_t, self, 0x100 + a2 * 4), (uint32_t)&cmp);
                    for (;;) {
                        if (si >= ListCount_465610(list)) break;
                        for (;;) {
                            uint32_t r;
                            if (si >= ListCount_465610(list)) break;
                            r = CALL_CDECL(cmp, o1.ptr + prevIdx * 12, o1.ptr + si * 12);
                            if (r != 0) break;
                            si++;
                        }
                        CALL_THIS(AT_Sort_Entries, self, o1.ptr, prevIdx, si - 1, a3);
                        prevIdx = si;
                        si++;
                    }
                } else if (a5 == -1) {
                    CALL_THIS(AT_Sort_Entries, self, o1.ptr, 0, ListCount_465610(list) - 1, a3);
                } else {
                    int s = 0;
                    int off = 0;
                    int val;
                    for (;;) {
                        if (s >= ListCount_465610(list) - 1) break;
                        val = Key_465610(a5, FIELD(uint32_t, o1.ptr, off));
                        if (val >= a6) break;
                        s++;
                        off += 12;
                    }
                    prevIdx = s;
                    ebx = ListCount_465610(list) - 1;
                    if (ebx > 0) {
                        int o = ebx * 12;
                        do {
                            val = Key_465610(a5, FIELD(uint32_t, o1.ptr, o));
                            if (val <= a7) break;
                            ebx--;
                            o -= 12;
                        } while (ebx > 0);
                    }
                    CALL_THIS(AT_Sort_GetComparer, self, (uint32_t)a5, (uint32_t)&cmp);
                    CALL_THIS(AT_Sort_Entries, self, o1.ptr, prevIdx, ebx, a3);
                }

                {
                    int idx = 0, off16 = 0;
                    uint32_t src = local28;
                    for (;;) {
                        uint32_t b = FIELD(uint32_t, list, 4);
                        uint32_t dst;
                        if (b == 0) cnt = 0; else cnt = (int)(FIELD(uint32_t, list, 8) - b) >> 4;
                        if (cnt <= idx) break;
                        dst = FIELD(uint32_t, b, off16 + 4);
                        idx++;
                        off16 += 0x10;
                        FIELD(uint32_t, dst, 0) = FIELD(uint32_t, src, 0);
                        FIELD(uint32_t, dst, 4) = FIELD(uint32_t, src, 4);
                        FIELD(uint32_t, dst, 8) = FIELD(uint32_t, src, 8);
                        src += 12;
                    }
                }
            }

            if (a2 != 3) {
                uint32_t list2 = (uint32_t)(a2 + 2) * 16 + self;
                int ebp = 0;
                int ebx = 0;
                for (;;) {
                    uint32_t q;
                    int si;
                    if (ebp >= ListCount_465610(list2)) break;
                    q = FIELD(uint32_t, FIELD(uint32_t, list, 4), ebx + 4);
                    si = 0;
                    if (FIELD(int, q, 4) > 0) {
                        uint32_t ep = (uint32_t)a2 * 16 + self + 0x24;
                        uint32_t ecx = (uint32_t)ebp << 4;
                        do {
                            uint32_t v = FIELD(uint32_t, q, 0);
                            uint32_t rec;
                            si++;
                            ebp++;
                            rec = FIELD(uint32_t, FIELD(uint32_t, ep, 0), ecx + 4);
                            ecx += 0x10;
                            FIELD(uint32_t, rec, 0x50) = v;
                            FIELD(uint32_t, rec, 0x14) = v;
                            q = FIELD(uint32_t, FIELD(uint32_t, list, 4), ebx + 4);
                        } while (si < FIELD(int, q, 4));
                    }
                    ebx += 0x10;
                }
            }
        }
    }

    FIELD(uint32_t, self, 0x100 + a2 * 4) = a3;
    o1.vtbl = ADDR(AutoArray_Vtable);
    if (o1.ptr != 0 && o1.flag != 0) {
        CALL(Mem_Free, o1.ptr);
    }
}
