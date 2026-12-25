#include "../decomp.h"

typedef struct Rect {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t right;  /* 0x08 */
    int32_t bottom; /* 0x0c */
} Rect;

typedef struct Vec16 {
    uint8_t alloc;   /* 0x00 */
    uint8_t pad[3];  /* 0x01 */
    uint32_t begin;  /* 0x04 */
    uint32_t end;    /* 0x08 */
    uint32_t cap;    /* 0x0c */
} Vec16;

_Static_assert(sizeof(Rect) == 16, "Rect");
_Static_assert(offsetof(Vec16, begin) == 4 && offsetof(Vec16, end) == 8 &&
               offsetof(Vec16, cap) == 0x0c && sizeof(Vec16) == 16, "Vec16");

static uint32_t ReadU32(uint32_t addr) {
    return FIELD(uint32_t, (void *)(uint32_t)addr, 0);
}

static void WriteU32(uint32_t addr, uint32_t value) {
    FIELD(uint32_t, (void *)(uint32_t)addr, 0) = value;
}

static void MakeRect(Rect *r, int32_t left, int32_t top, int32_t right, int32_t bottom) {
    WIN32(SetRect, r, left, top, right, bottom);
}

static void VecAppend(Vec16 *v, void *elem) {
    CALL(Vector_InsertRectRefs, v, v->end, 1, elem);
}

/* merges overlapping/close rectangles, clips them against pending records, and rebuilds the rectangle list */
GAME_FN(0x4a70e0, THISCALL, void, RectList_Merge, (uint8_t *self)) {
    uint32_t rectBase = FIELD(uint32_t, self, 0x08);
    uint32_t rectStride = FIELD(uint32_t, self, 0x0c);
    uint32_t scoreBase = FIELD(uint32_t, self, 0x20);
    uint32_t scoreStride = FIELD(uint32_t, self, 0x24);
    int32_t n = (int32_t)FIELD(uint32_t, self, 0x34);
    int32_t i = 0;

    while (i < n - 1) {
        int32_t j = i + 1;
        int32_t jstart = j;
        int32_t lim = n - 1;

        while (j < n) {
            uint32_t pi = rectBase + rectStride * (uint32_t)i;
            uint32_t pj = rectBase + rectStride * (uint32_t)j;
            int32_t si = (int32_t)ReadU32(scoreBase + scoreStride * (uint32_t)i);
            int32_t sj = (int32_t)ReadU32(scoreBase + scoreStride * (uint32_t)j);

            int32_t il = (int32_t)ReadU32(pi + 0x00);
            int32_t it = (int32_t)ReadU32(pi + 0x04);
            int32_t ir = (int32_t)ReadU32(pi + 0x08);
            int32_t ib = (int32_t)ReadU32(pi + 0x0c);
            int32_t jl = (int32_t)ReadU32(pj + 0x00);
            int32_t jt = (int32_t)ReadU32(pj + 0x04);
            int32_t jr = (int32_t)ReadU32(pj + 0x08);
            int32_t jb = (int32_t)ReadU32(pj + 0x0c);

            int32_t ul = (il < jl) ? il : jl;
            int32_t ut = (it < jt) ? it : jt;
            int32_t ur = (ir > jr) ? ir : jr;
            int32_t ub = (ib > jb) ? ib : jb;

            uint32_t area = ((uint32_t)ub - (uint32_t)ut) *
                            ((uint32_t)ur - (uint32_t)ul);
            uint32_t val = area - (uint32_t)sj - (uint32_t)si;

            if ((int32_t)val <= 0) {
                WriteU32(scoreBase + scoreStride * (uint32_t)i, area);
                MakeRect((Rect *)(uint32_t)pi, ul, ut, ur, ub);

                if (j != lim) {
                    uint32_t plim = rectBase + rectStride * (uint32_t)lim;
                    WriteU32(scoreBase + scoreStride * (uint32_t)j,
                             ReadU32(scoreBase + scoreStride * (uint32_t)lim));
                    WriteU32(pj + 0x00, ReadU32(plim + 0x00));
                    WriteU32(pj + 0x04, ReadU32(plim + 0x04));
                    WriteU32(pj + 0x08, ReadU32(plim + 0x08));
                    WriteU32(pj + 0x0c, ReadU32(plim + 0x0c));
                }

                n--;
                lim--;
            } else {
                j++;
            }
        }

        i = jstart;
    }

    FIELD(uint32_t, self, 0x34) = (uint32_t)n;

    {
        uint32_t srcBegin = FIELD(uint32_t, self, 0x40);

        if (srcBegin != 0) {
            uint32_t srcEnd = FIELD(uint32_t, self, 0x44);
            int32_t m = ((int32_t)(srcEnd - srcBegin)) >> 4;

            if (m > 0) {
                uint8_t junk = ORIG_STACK(uint8_t, 0x4b);
                Vec16 B;
                Rect tmp;
                int32_t ncur;
                int32_t k;
                int32_t remaining;
                uint32_t srcOffset;

                B.alloc = junk;
                B.pad[0] = ORIG_STACK(uint8_t, 0x39);
                B.pad[1] = ORIG_STACK(uint8_t, 0x3a);
                B.pad[2] = ORIG_STACK(uint8_t, 0x3b);
                B.begin = 0;
                B.end = 0;
                B.cap = 0;

                ncur = (int32_t)FIELD(uint32_t, self, 0x34);
                k = 0;
                while (k < ncur) {
                    uint32_t rp = rectBase + rectStride * (uint32_t)k;
                    VecAppend(&B, (void *)(uint32_t)rp);
                    k++;
                }

                remaining = m;
                srcOffset = 0;

                do {
                    uint32_t vbase = FIELD(uint32_t, self, 0x40);
                    uint32_t vptr = vbase + srcOffset;
                    uint32_t qptr = ReadU32(vptr + 0x04);

                    int32_t qleft = (int32_t)ReadU32(qptr + 0x00);
                    int32_t qtop = (int32_t)ReadU32(qptr + 0x04);
                    int32_t qright = (int32_t)ReadU32(qptr + 0x08);
                    int32_t qbottom = (int32_t)ReadU32(qptr + 0x0c);

                    Vec16 A;
                    uint32_t bOff = 0;
                    uint32_t bIdx = 0;

                    A.alloc = junk;
                    A.pad[0] = ORIG_STACK(uint8_t, 0x25);
                    A.pad[1] = ORIG_STACK(uint8_t, 0x26);
                    A.pad[2] = ORIG_STACK(uint8_t, 0x27);
                    A.begin = 0;
                    A.end = 0;
                    A.cap = 0;

                    while (1) {
                        uint32_t bb = B.begin;
                        int32_t cntB;

                        if (bb == 0)
                            break;

                        cntB = ((int32_t)(B.end - bb)) >> 4;
                        if (bIdx >= (uint32_t)cntB)
                            break;

                        {
                            uint32_t bp = bb + bOff;
                            int32_t bleft = (int32_t)ReadU32(bp + 0x00);
                            int32_t btop = (int32_t)ReadU32(bp + 0x04);
                            int32_t bright = (int32_t)ReadU32(bp + 0x08);
                            int32_t bbottom = (int32_t)ReadU32(bp + 0x0c);

                            if (qbottom <= btop) {
                                VecAppend(&A, (void *)(uint32_t)bp);
                                goto next_b;
                            }
                            if (bbottom < qtop) {
                                VecAppend(&A, (void *)(uint32_t)bp);
                                goto next_b;
                            }
                            if (qright <= bleft) {
                                VecAppend(&A, (void *)(uint32_t)bp);
                                goto next_b;
                            }
                            if (bright < qleft) {
                                VecAppend(&A, (void *)(uint32_t)bp);
                                goto next_b;
                            }

                            if (qleft > bleft)
                                goto label_743e;
                            if (qtop > btop)
                                goto label_754b;
                            if (bright > qright)
                                goto label_743e;
                            if (bbottom <= qbottom)
                                goto next_b;

                        label_743e:
                            if (qtop > btop)
                                goto label_754b;
                            if (bbottom > qbottom)
                                goto label_74b3;

                            if (bleft < qleft) {
                                MakeRect(&tmp, bleft, btop, qleft, bbottom);
                                VecAppend(&A, &tmp);
                            }
                            if (qright < bright) {
                                MakeRect(&tmp, qright, btop, bright, bbottom);
                                VecAppend(&A, &tmp);
                            }
                            goto next_b;

                        label_74b3:
                            if (bleft < qleft) {
                                MakeRect(&tmp, bleft, btop, qleft, qbottom);
                                VecAppend(&A, &tmp);
                            }
                            if (qright < bright) {
                                MakeRect(&tmp, qright, btop, bright, qbottom);
                                VecAppend(&A, &tmp);
                            }
                            MakeRect(&tmp, bleft, qbottom, bright, bbottom);
                            VecAppend(&A, &tmp);
                            goto next_b;

                        label_754b:
                            MakeRect(&tmp, bleft, btop, bright, qtop);
                            VecAppend(&A, &tmp);

                            if (bbottom > qbottom)
                                goto label_75e4;

                            if (qright < bright) {
                                MakeRect(&tmp, qright, qtop, bright, bbottom);
                                VecAppend(&A, &tmp);
                                goto next_b;
                            }
                            if (bleft < qleft) {
                                MakeRect(&tmp, bleft, qtop, qleft, bbottom);
                                VecAppend(&A, &tmp);
                            }
                            goto next_b;

                        label_75e4:
                            if (bleft < qleft) {
                                MakeRect(&tmp, bleft, qtop, qleft, qbottom);
                                VecAppend(&A, &tmp);
                            }
                            if (qright < bright) {
                                MakeRect(&tmp, qright, qtop, bright, qbottom);
                                VecAppend(&A, &tmp);
                            }
                            MakeRect(&tmp, bleft, qbottom, bright, bbottom);
                            VecAppend(&A, &tmp);
                        }

                    next_b:
                        bIdx++;
                        bOff += 0x10;
                    }

                    {
                        int32_t countA = (A.begin == 0)
                            ? 0
                            : (((int32_t)(A.end - A.begin)) >> 4);
                        int32_t countB = (B.begin == 0)
                            ? 0
                            : (((int32_t)(B.end - B.begin)) >> 4);

                        if ((uint32_t)countA > (uint32_t)countB) {
                            uint32_t asize = CALL(Vector_CountRefs, &A);
                            uint32_t bcap = CALL(Vector_CountRectRefs, &B);

                            if (asize > bcap) {
                                uint32_t newbuf;
                                int32_t sz;
                                uint32_t newend;

                                CALL_THIS(AT_Vector8_DestroyNothing, &B, B.begin, B.end);
                                CALL(Mem_Free, B.begin);

                                sz = (int32_t)CALL(Vector_CountRefs, &A);
                                if (sz < 0)
                                    sz = 0;

                                newbuf = CALL(Mem_Alloc, (uint32_t)sz << 4);
                                B.begin = newbuf;

                                newend = CALL_THIS(AT_Vector_CopyRectRefs, &B, A.begin, A.end, newbuf);
                                B.end = newend;
                                B.cap = newend;
                            } else {
                                uint32_t bsize = CALL(Vector_CountRefs, &B);
                                uint32_t bytes = bsize << 4;
                                uint32_t asize2;

                                CALL(Vector_CopyRects, A.begin, A.begin + bytes, B.begin);
                                CALL_THIS(AT_Vector_CopyRectRefs, &B, A.begin + bytes, A.end, B.end);

                                asize2 = CALL(Vector_CountRefs, &A);
                                B.end = B.begin + (asize2 << 4);
                            }
                        } else {
                            if (A.begin != A.end) {
                                uint32_t s = A.begin;
                                uint32_t d = B.begin;

                                do {
                                    WriteU32(d + 0x00, ReadU32(s + 0x00));
                                    WriteU32(d + 0x04, ReadU32(s + 0x04));
                                    WriteU32(d + 0x08, ReadU32(s + 0x08));
                                    WriteU32(d + 0x0c, ReadU32(s + 0x0c));
                                    s += 0x10;
                                    d += 0x10;
                                } while (s != A.end);
                            }

                            if (A.begin == 0) {
                                B.end = B.begin;
                            } else {
                                uint32_t ca = (uint32_t)(((int32_t)(A.end - A.begin)) >> 4);
                                B.end = B.begin + (ca << 4);
                            }
                        }
                    }

                    CALL(Mem_Free, A.begin);
                    A.begin = 0;
                    A.end = 0;
                    A.cap = 0;

                    srcOffset += 0x10;
                    remaining--;
                } while (remaining != 0);

                {
                    int32_t finalCount = (B.begin == 0)
                        ? 0
                        : (((int32_t)(B.end - B.begin)) >> 4);

                    uint32_t sBegin;
                    uint32_t sEnd;

                    FIELD(uint32_t, self, 0x34) = 0;

                    sBegin = FIELD(uint32_t, self, 0x40);
                    sEnd = FIELD(uint32_t, self, 0x44);

                    if (sBegin != sEnd) {
                        uint32_t cur = sBegin;
                        do {
                            uint32_t vtbl = ReadU32(cur);
                            uint32_t fn = ReadU32(vtbl);
                            CALL_THIS(fn, (void *)(uint32_t)cur, 0);
                            cur += 0x10;
                        } while (cur != sEnd);
                    }

                    FIELD(uint32_t, self, 0x44) = sBegin;

                    if ((int32_t)FIELD(uint32_t, self, 0x38) < finalCount) {
                        int32_t allocCount = finalCount + 1;
                        uint32_t buf1;
                        uint32_t buf2;

                        FIELD(uint32_t, self, 0x18) = 0;
                        FIELD(uint32_t, self, 0x14) = 0;

                        buf1 = CALL(Mem_Alloc, (uint32_t)allocCount << 4);
                        CALL(SharedBuffer_Release, self + 0x04);

                        if (buf1 != 0) {
                            FIELD(uint32_t, self, 0x08) = buf1;
                            FIELD(uint32_t, self, 0x0c) = 0x10;
                            FIELD(uint32_t, self, 0x18) = (uint32_t)(self + 0x04);
                            FIELD(uint32_t, self, 0x14) = (uint32_t)(self + 0x04);
                            FIELD(uint32_t, self, 0x10) = (uint32_t)allocCount;
                        }

                        FIELD(uint32_t, self, 0x30) = 0;
                        FIELD(uint32_t, self, 0x2c) = 0;

                        buf2 = CALL(Mem_Alloc, (uint32_t)allocCount << 2);
                        CALL(SharedBuffer_Release, self + 0x1c);

                        if (buf2 != 0) {
                            FIELD(uint32_t, self, 0x20) = buf2;
                            FIELD(uint32_t, self, 0x24) = 4;
                            FIELD(uint32_t, self, 0x30) = (uint32_t)(self + 0x1c);
                            FIELD(uint32_t, self, 0x2c) = (uint32_t)(self + 0x1c);
                            FIELD(uint32_t, self, 0x28) = (uint32_t)allocCount;
                        }

                        FIELD(uint32_t, self, 0x38) = (uint32_t)finalCount;
                    }

                    if (finalCount > 0) {
                        uint32_t bb = B.begin;
                        uint32_t off = 0;
                        int32_t cnt = finalCount;

                        do {
                            int32_t left = (int32_t)ReadU32(bb + off + 0x00);
                            int32_t top = (int32_t)ReadU32(bb + off + 0x04);
                            int32_t right = (int32_t)ReadU32(bb + off + 0x08);
                            int32_t bottom = (int32_t)ReadU32(bb + off + 0x0c);

                            CALL(RectList_Add, self, left, top, right, bottom, finalCount);

                            off += 0x10;
                            cnt--;
                        } while (cnt != 0);
                    }

                    CALL(Mem_Free, B.begin);
                }
            }
        }
    }
}
