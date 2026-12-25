#include "../decomp.h"

/* per-frame update of visual/UI state, timing entries and display objects */
GAME_FN(0x421630, THISCALL, void, LanScreen_Draw, (uint8_t *self, uint8_t *arg1))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    CALL(LanScreen_Update, self);

    uint32_t arg_vtbl0 = FIELD(uint32_t, arg1, 0);
    uint32_t r0 = CALL(ImageList_Get, self + 0x10, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)arg_vtbl0, 0xc), arg1, r0, 0, 0, 0, 0, 0);

    uint32_t obj18 = FIELD(uint32_t, self, 0x18);
    int32_t time0 = (int32_t)FIELD(uint32_t, (uint8_t *)obj18, 0xc);
    uint32_t r1 = CALL(ImageList_Get, self + 0x10, 1);
    uint32_t arg_vtbl1 = FIELD(uint32_t, arg1, 0);
    FIELD(uint32_t, frame, 0x24) = arg_vtbl1;
    int32_t q0 = time0 / 1000;
    uint32_t cc0 = FIELD(uint32_t, self, 0xcc);
    uint32_t vt1 = FIELD(uint32_t, frame, 0x24);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)vt1, 0xc), arg1, r1, (uint32_t)q0, cc0, 0, 0, 0);

    CALL(TextInput_Draw, self + 0xdc, arg1);

    uint32_t o6 = CALL(ImageList_Get, self + 0x10, 6);
    uint32_t o6vt = FIELD(uint32_t, (uint8_t *)o6, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)o6vt, 0x38), (uint8_t *)o6, frame + 0x24, frame + 0x30);

    uint32_t obj18b = FIELD(uint32_t, self, 0x18);
    int32_t time34 = (int32_t)FIELD(uint32_t, (uint8_t *)obj18b, 0x34);
    FIELD(uint32_t, frame, 0x10) = (uint32_t)time34;

    int32_t st0 = (int32_t)FIELD(uint32_t, self, 0x9c);
    int32_t tidx;
    if (st0 < 2) {
        tidx = 4;
    } else if (st0 == 2) {
        int32_t v = (int32_t)FIELD(uint32_t, self, 0xa4) / 2;
        int32_t e = (v > 3) ? 3 : v;
        tidx = 3 - e;
    } else {
        tidx = 0;
    }
    uint32_t tlow = *(uint32_t *)(uint32_t)(ADDR(LanScreen_RangeLowTable) + tidx * 4);
    uint32_t thigh = *(uint32_t *)(uint32_t)(ADDR(LanScreen_RangeHighTable) + tidx * 4);
    uint32_t s24val = FIELD(uint32_t, frame, 0x24);

    FIELD(uint32_t, frame, 0x38) = tlow;
    FIELD(uint32_t, frame, 0x34) = 0;
    FIELD(uint32_t, frame, 0x3c) = s24val;
    FIELD(uint32_t, frame, 0x40) = thigh;

    uint32_t o6b = CALL(ImageList_Get, self + 0x10, 6);
    FIELD(uint32_t, frame, 0x20) = o6b;

    int32_t q34 = time34 / 1000;
    int32_t rem34 = (int32_t)((uint32_t)(time34 % 1000) + tlow);
    uint32_t arg_vtbl2 = FIELD(uint32_t, arg1, 0);
    CALL_THIS(FIELD(uint32_t, (uint8_t *)arg_vtbl2, 0x8), arg1,
              FIELD(uint32_t, frame, 0x20), (uint32_t)q34, (uint32_t)rem34,
              frame + 0x34, 0, 0);

    int32_t d4 = (int32_t)FIELD(uint32_t, self, 0xd4);
    if (d4 >= 0) {
        uint32_t tidx2 = (d4 == 0) ? 10u : 9u;
        FIELD(uint32_t, frame, 0x24) = tidx2;
        uint32_t o9 = CALL(ImageList_Get, self + 0x10, tidx2);
        uint32_t o9vt = FIELD(uint32_t, (uint8_t *)o9, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)o9vt, 0x38), (uint8_t *)o9,
                  frame + 0x2c, frame + 0x30);

        uint32_t obj18c = FIELD(uint32_t, self, 0x18);
        uint32_t dur_addr = obj18c + tidx2 * 8 + 4;
        int32_t dur = (int32_t)FIELD(uint32_t, (uint8_t *)dur_addr, 0);
        FIELD(uint32_t, frame, 0x10) = (uint32_t)dur;

        int32_t base0 = (int32_t)FIELD(uint32_t, (uint8_t *)obj18c, 0xc) / 1000;
        int32_t sumQ = dur / 1000 + base0;
        uint32_t sumRem = (uint32_t)(dur % 1000) + FIELD(uint32_t, self, 0xcc);

        uint32_t arg_vtbl3 = FIELD(uint32_t, arg1, 0);
        FIELD(uint32_t, frame, 0x24) = arg_vtbl3;
        uint32_t u9 = CALL(ImageList_Get, self + 0x10, tidx2);
        uint32_t vt9 = FIELD(uint32_t, frame, 0x24);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vt9, 0xc), arg1, u9,
                  (uint32_t)sumQ, sumRem, 0, 0, 0);
    }

    int32_t st2 = (int32_t)FIELD(uint32_t, self, 0x9c);
    if (st2 >= 5) {
        int32_t d4b = (int32_t)FIELD(uint32_t, self, 0xd4);
        if (d4b == 0) {
            uint32_t obj18d = FIELD(uint32_t, self, 0x18);
            FIELD(uint32_t, frame, 0x10) = 0xe;
            FIELD(uint32_t, frame, 0x24) = 0;

            int32_t baseQ = (int32_t)FIELD(uint32_t, (uint8_t *)obj18d, 0xc) / 1000;
            uint32_t mgr = FIELD(uint32_t, self, 0x60);
            FIELD(uint32_t, frame, 0x34) = (uint32_t)baseQ;
            FIELD(uint32_t, frame, 0x38) = FIELD(uint32_t, self, 0xcc);

            uint32_t mgr_vt = FIELD(uint32_t, (uint8_t *)mgr, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)mgr_vt, 0), (uint8_t *)mgr, frame + 0x10);

            uint32_t id = FIELD(uint32_t, frame, 0x10);
            uint32_t self_vt = FIELD(uint32_t, self, 0x10);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)self_vt, 0x8), self + 0x10, id, 0xffffffff);

            uint32_t arr = FIELD(uint32_t, self, 0x38);
            FIELD(uint32_t, (uint8_t *)(arr + id * 4), 0) = 0;

            uint32_t objs = FIELD(uint32_t, self, 0x70);
            uint32_t oid = FIELD(uint32_t, (uint8_t *)(objs + id * 8 + 4), 0);
            uint32_t oidvt = FIELD(uint32_t, (uint8_t *)oid, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)oidvt, 0x38), (uint8_t *)oid,
                      frame + 0x2c, frame + 0x1c);

            FIELD(uint32_t, frame, 0x20) = 0;
            FIELD(uint32_t, frame, 0x18) = 0;

            for (;;) {
                uint32_t begin = FIELD(uint32_t, self, 0xbfc);
                if (begin == 0) break;
                uint32_t end = FIELD(uint32_t, self, 0xc00);
                uint32_t cnt = (uint32_t)((int32_t)(end - begin) >> 4);
                uint32_t idx = FIELD(uint32_t, frame, 0x18);
                if (idx >= cnt) break;

                uint32_t elem = FIELD(uint32_t,
                    (uint8_t *)(begin + FIELD(uint32_t, frame, 0x20) + 4), 0);
                FIELD(uint32_t, frame, 0x30) = elem;

                if (FIELD(uint32_t, (uint8_t *)elem, 0) != 0) {
                    uint32_t obj18e = FIELD(uint32_t, self, 0x18);
                    int32_t bypass = (int32_t)FIELD(uint32_t, (uint8_t *)obj18e, 0x74);
                    uint32_t d0 = FIELD(uint32_t, self, 0xd0);
                    FIELD(uint32_t, frame, 0x10) = (uint32_t)bypass;

                    if (idx == d0) {
                        if (FIELD(uint32_t, self, 0x9c) == 6 ||
                            (GAME_VAR(uint8_t, ADDR(Game_FrameCount)) & 2) != 0) {
                            uint32_t mgr2 = FIELD(uint32_t, self, 0x60);
                            uint32_t mgr2_vt = FIELD(uint32_t, (uint8_t *)mgr2, 0);
                            FIELD(uint32_t, frame, 0x14) = 0xe;
                            CALL_THIS(FIELD(uint32_t, (uint8_t *)mgr2_vt, 0),
                                      (uint8_t *)mgr2, frame + 0x14);

                            uint32_t id2 = FIELD(uint32_t, frame, 0x14);
                            uint32_t svt = FIELD(uint32_t, self, 0x10);
                            CALL_THIS(FIELD(uint32_t, (uint8_t *)svt, 0x8),
                                      self + 0x10, id2, 0xffffffff);

                            uint32_t arr2 = FIELD(uint32_t, self, 0x38);
                            FIELD(uint32_t, (uint8_t *)(arr2 + id2 * 4), 0) = 0;

                            uint32_t arg_vt_local = FIELD(uint32_t, arg1, 0);
                            FIELD(uint32_t, frame, 0x28) = arg_vt_local;
                            int32_t qbp = bypass / 1000;
                            int32_t rbp = bypass % 1000;
                            uint32_t idx2 = FIELD(uint32_t, frame, 0x18);
                            uint32_t prod = idx2 * FIELD(uint32_t, frame, 0x1c);
                            uint32_t sum3 = (uint32_t)rbp +
                                            FIELD(uint32_t, frame, 0x38) + prod;
                            uint32_t arg2v = (uint32_t)qbp +
                                             FIELD(uint32_t, frame, 0x34);

                            uint32_t objs2 = FIELD(uint32_t, self, 0x70);
                            uint32_t objid2 = FIELD(uint32_t,
                                (uint8_t *)(objs2 + id2 * 8 + 4), 0);
                            uint32_t vt_local = FIELD(uint32_t, frame, 0x28);
                            uint32_t arg_from_slot = FIELD(uint32_t, frame, 0x48);
                            CALL_THIS(FIELD(uint32_t, (uint8_t *)vt_local, 0x4c),
                                      (uint8_t *)arg_from_slot, objid2,
                                      arg2v, sum3, 0, 0, 0);
                        }
                    }

                    uint32_t curIdx = FIELD(uint32_t, frame, 0x18);
                    int32_t bypass2 = (int32_t)FIELD(uint32_t, frame, 0x10);
                    int32_t s1c = (int32_t)FIELD(uint32_t, frame, 0x1c);
                    int32_t s2c = (int32_t)FIELD(uint32_t, frame, 0x2c);
                    int32_t baseQ2 = (int32_t)FIELD(uint32_t, frame, 0x34);
                    uint32_t cc_stored = FIELD(uint32_t, frame, 0x38);
                    int32_t qbp2 = bypass2 / 1000;
                    int32_t rbp2 = bypass2 % 1000;
                    uint32_t prod2 = curIdx * (uint32_t)s1c;
                    uint32_t value1 = (uint32_t)(s1c / 2) + cc_stored +
                                      (uint32_t)rbp2 + prod2;
                    uint32_t value2 = (uint32_t)(s2c / 2) +
                                      (uint32_t)baseQ2 + (uint32_t)qbp2;

                    uint32_t elemPtr = FIELD(uint32_t, frame, 0x30);
                    uint32_t arg_vt_common = FIELD(uint32_t, arg1, 0);
                    uint32_t arg_from_slot2 = FIELD(uint32_t, frame, 0x48);
                    CALL_THIS(FIELD(uint32_t, (uint8_t *)arg_vt_common, 0x50),
                              (uint8_t *)arg_from_slot2,
                              elemPtr + 0x14, value2, value1, 0, 0x100);

                    FIELD(uint32_t, frame, 0x24) =
                        FIELD(uint32_t, frame, 0x24) + 1;
                }

                FIELD(uint32_t, frame, 0x18) =
                    FIELD(uint32_t, frame, 0x18) + 1;
                FIELD(uint32_t, frame, 0x20) =
                    FIELD(uint32_t, frame, 0x20) + 0x10;
            }

            if (FIELD(uint32_t, frame, 0x24) == 0) {
                uint32_t obj18f = FIELD(uint32_t, self, 0x18);
                uint32_t mgr3 = FIELD(uint32_t, self, 0x60);
                FIELD(uint32_t, frame, 0x48) = 0xd;
                int32_t defTime = (int32_t)FIELD(uint32_t, (uint8_t *)obj18f, 0x6c);
                FIELD(uint32_t, frame, 0x10) = (uint32_t)defTime;

                uint32_t mgr3_vt = FIELD(uint32_t, (uint8_t *)mgr3, 0);
                CALL_THIS(FIELD(uint32_t, (uint8_t *)mgr3_vt, 0),
                          (uint8_t *)mgr3, frame + 0x48);

                uint32_t id3 = FIELD(uint32_t, frame, 0x48);
                uint32_t svt3 = FIELD(uint32_t, self, 0x10);
                CALL_THIS(FIELD(uint32_t, (uint8_t *)svt3, 0x8),
                          self + 0x10, id3, 0xffffffff);

                uint32_t arr3 = FIELD(uint32_t, self, 0x38);
                FIELD(uint32_t, (uint8_t *)(arr3 + id3 * 4), 0) = 0;

                int32_t q3 = defTime / 1000;
                int32_t r3 = defTime % 1000;
                uint32_t arg_vt3 = FIELD(uint32_t, arg1, 0);
                FIELD(uint32_t, frame, 0x30) = arg_vt3;
                uint32_t objs3 = FIELD(uint32_t, self, 0x70);
                uint32_t objid3 = FIELD(uint32_t,
                    (uint8_t *)(objs3 + id3 * 8 + 4), 0);
                CALL_THIS(FIELD(uint32_t, (uint8_t *)arg_vt3, 0x8), arg1,
                          objid3, (uint32_t)q3, (uint32_t)r3, 0, 0, 0);
            }
        } else if (st2 == 7) {
            uint32_t obj18g = FIELD(uint32_t, self, 0x18);
            int32_t time64 = (int32_t)FIELD(uint32_t, (uint8_t *)obj18g, 0x64);
            FIELD(uint32_t, frame, 0x10) = (uint32_t)time64;

            uint32_t arg_vtbl4 = FIELD(uint32_t, arg1, 0);
            FIELD(uint32_t, frame, 0x48) = arg_vtbl4;
            int32_t q64 = time64 / 1000;
            int32_t r64 = time64 % 1000;
            uint32_t u12 = CALL(ImageList_Get, self + 0x10, 0xc);
            uint32_t vt4 = FIELD(uint32_t, frame, 0x48);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)vt4, 0x8), arg1, u12,
                      (uint32_t)q64, (uint32_t)r64, 0, 0, 0);
        }
    }

    uint32_t st3 = FIELD(uint32_t, self, 0x9c);
    if (st3 == 1 || st3 == 3) {
        uint32_t idx3 = (st3 == 1) ? 3u : 8u;
        FIELD(uint32_t, frame, 0x48) = idx3;
        uint32_t obj18h = FIELD(uint32_t, self, 0x18);
        int32_t dur3 = (int32_t)FIELD(uint32_t,
            (uint8_t *)(obj18h + idx3 * 8 + 4), 0);
        FIELD(uint32_t, frame, 0x10) = (uint32_t)dur3;

        uint32_t mgr4 = FIELD(uint32_t, self, 0x60);
        uint32_t mgr4_vt = FIELD(uint32_t, (uint8_t *)mgr4, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)mgr4_vt, 0),
                  (uint8_t *)mgr4, frame + 0x48);

        uint32_t id4 = FIELD(uint32_t, frame, 0x48);
        uint32_t svt4 = FIELD(uint32_t, self, 0x10);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)svt4, 0x8),
                  self + 0x10, id4, 0xffffffff);

        uint32_t arr4 = FIELD(uint32_t, self, 0x38);
        FIELD(uint32_t, (uint8_t *)(arr4 + id4 * 4), 0) = 0;

        int32_t q4 = dur3 / 1000;
        int32_t r4 = dur3 % 1000;
        uint32_t arg_vt4 = FIELD(uint32_t, arg1, 0);
        FIELD(uint32_t, frame, 0x30) = arg_vt4;
        uint32_t objs4 = FIELD(uint32_t, self, 0x70);
        uint32_t objid4 = FIELD(uint32_t, (uint8_t *)(objs4 + id4 * 8 + 4), 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)arg_vt4, 0xc), arg1,
                  objid4, (uint32_t)q4, (uint32_t)r4, 0, 0, 0);
    }

    int32_t d8 = (int32_t)FIELD(uint32_t, self, 0xd8);
    if (d8 >= 0) {
        uint8_t *ctr = (uint8_t *)FIELD(uint32_t, self, 0xc) + 0x38c;

        if (FIELD(uint32_t, ctr, 0x18) == 0) {
            uint32_t alloc = CALL(Surface_MakeNew);
            FIELD(uint32_t, frame, 0x48) = alloc;
            uint32_t vt14 = FIELD(uint32_t, ctr, 0x14);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)vt14, 4), ctr + 0x14);
            alloc = FIELD(uint32_t, frame, 0x48);
            if (alloc != 0) {
                FIELD(uint32_t, ctr, 0x18) = alloc;
                FIELD(uint32_t, ctr, 0x20) = (uint32_t)(ctr + 0x14);
                FIELD(uint32_t, ctr, 0x1c) = (uint32_t)(ctr + 0x14);
            }
            uint32_t object = FIELD(uint32_t, ctr, 0x18);
            uint32_t object_vt = FIELD(uint32_t, (uint8_t *)object, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)object_vt, 0x68),
                      (uint8_t *)object, 0x320, 0x258, 0);
            uint32_t object_after = FIELD(uint32_t, ctr, 0x18);
            FIELD(uint8_t, (uint8_t *)object_after, 0x7a) = 1;
        }

        uint32_t object = FIELD(uint32_t, ctr, 0x18);
        uint32_t object_vt = FIELD(uint32_t, (uint8_t *)object, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)object_vt, 0xc),
                  (uint8_t *)object, (uint32_t)arg1, 0, 0, 0, 0, 0);

        if ((int32_t)FIELD(uint32_t, self, 0xd8) == 4) {
            if (FIELD(uint32_t, ctr, 0x28) == 0) {
                uint32_t alloc2 = CALL(Surface_MakeNew);
                FIELD(uint32_t, frame, 0x48) = alloc2;
                uint32_t vt24 = FIELD(uint32_t, ctr, 0x24);
                CALL_THIS(FIELD(uint32_t, (uint8_t *)vt24, 4), ctr + 0x24);
                alloc2 = FIELD(uint32_t, frame, 0x48);
                if (alloc2 != 0) {
                    FIELD(uint32_t, ctr, 0x28) = alloc2;
                    FIELD(uint32_t, ctr, 0x30) = (uint32_t)(ctr + 0x24);
                    FIELD(uint32_t, ctr, 0x2c) = (uint32_t)(ctr + 0x24);
                }
                uint32_t object2 = FIELD(uint32_t, ctr, 0x28);
                uint32_t object2_vt = FIELD(uint32_t, (uint8_t *)object2, 0);
                CALL_THIS(FIELD(uint32_t, (uint8_t *)object2_vt, 0x68),
                          (uint8_t *)object2, 0x320, 0x258, 0);
                uint32_t object2_after = FIELD(uint32_t, ctr, 0x28);
                FIELD(uint8_t, (uint8_t *)object2_after, 0x7a) = 1;
            }

            uint32_t object2 = FIELD(uint32_t, ctr, 0x28);
            uint32_t object2_vt = FIELD(uint32_t, (uint8_t *)object2, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)object2_vt, 0xc),
                      (uint8_t *)object2, (uint32_t)arg1, 0, 0, 0, 0, 0);

            ctr = (uint8_t *)FIELD(uint32_t, self, 0xc) + 0x38c;
            if (FIELD(uint32_t, ctr, 0x28) == 0) {
                uint32_t alloc3 = CALL(Surface_MakeNew);
                uint32_t vt24b = FIELD(uint32_t, ctr, 0x24);
                CALL_THIS(FIELD(uint32_t, (uint8_t *)vt24b, 4), ctr + 0x24);
                if (alloc3 != 0) {
                    FIELD(uint32_t, ctr, 0x28) = alloc3;
                    FIELD(uint32_t, ctr, 0x30) = (uint32_t)(ctr + 0x24);
                    FIELD(uint32_t, ctr, 0x2c) = (uint32_t)(ctr + 0x24);
                }
                uint32_t object3 = FIELD(uint32_t, ctr, 0x28);
                uint32_t object3_vt = FIELD(uint32_t, (uint8_t *)object3, 0);
                CALL_THIS(FIELD(uint32_t, (uint8_t *)object3_vt, 0x68),
                          (uint8_t *)object3, 0x320, 0x258, 0);
                uint32_t object3_after = FIELD(uint32_t, ctr, 0x28);
                FIELD(uint8_t, (uint8_t *)object3_after, 0x7a) = 1;
            }

            uint32_t object4 = FIELD(uint32_t, ctr, 0x28);
            CALL(Surface_FadeRect, (uint8_t *)object4, 0x80, 0);
        }

        ctr = (uint8_t *)FIELD(uint32_t, self, 0xc) + 0x38c;
        CALL(Transition_Start, ctr, 0x20, 0x10, 0, 0x100);

        uint8_t *obj4 = (uint8_t *)FIELD(uint32_t, self, 4);
        uint32_t obj4vt = FIELD(uint32_t, obj4, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)obj4vt, 0), obj4,
                  FIELD(uint32_t, self, 0xd8));

        uint32_t rv = CALL(Save_IsReadOnly);
        if (rv == 0) {
            CALL(LanScreen_SaveSettings, self);
        }
        CALL(Save_Reload);
    }
}
