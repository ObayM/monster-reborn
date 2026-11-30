#include "../decomp.h"

static uint32_t dv_431750(uint32_t num, int32_t den) { return (uint32_t)((int32_t)num / den); }
static uint32_t shl20_431750(int32_t v) { return (uint32_t)v << 20; }
static int32_t sar20_431750(uint32_t v) { return (int32_t)v >> 20; }

/* textured polygon blit with 16-bit table blend, optional clip rect (scanline edge walker) */
GAME_FN(0x431750, CDECLCALL, uint32_t, Poly_BlendBlit_431750, (uint32_t param_1, int32_t *param_2, uint32_t param_3, int32_t *param_4, uint32_t param_5, uint32_t param_6, int32_t *param_7, int32_t *param_8, int32_t *param_9, uint32_t param_10, int32_t param_11)) {
    int32_t *P = param_8, *Q = param_7;
    int32_t n = param_11;
    int32_t i, k, nx, prv;
    int32_t minIdx = 0, maxIdx = 0;
    int32_t minX, minY, maxX, maxY;
    int32_t lastIdx, prevPlus, next, ymin, cross;
    int32_t cntA = 0, cntB = 0, startB, endA;
    int32_t *A, *B, *QA, *QB;
    int32_t dstPitch, srcPitch;
    uint32_t dstBase, srcBase, sub;
    int32_t y, maxY2, idxA = 0, idxB = 0;
    uint32_t clipL = 0, clipR = 0;
    int32_t top = 0, bottom = 0;
    uint32_t accLx = 0, accLu = 0, accLv = 0, stLx = 0, stLu = 0, stLv = 0;
    uint32_t accRx = 0, accRu = 0, accRv = 0, stRx = 0, stRu = 0, stRv = 0;
    int32_t *p;

    if (param_9 == NULL) param_9 = (int32_t *)((uint32_t)(uintptr_t)param_4 + 0xc);

    minX = P[0]; minY = P[1]; maxX = minX; maxY = minY;
    for (i = 1; i < n; i++) {
        int32_t x = P[i * 2], yy = P[i * 2 + 1];
        if (yy < minY) { minY = yy; minIdx = i; minX = x; }
        else if (yy == minY && x < minX) { minIdx = i; minX = x; }
        else if (maxY < yy || (maxY == yy && maxX < x)) { maxX = x; maxY = yy; maxIdx = i; }
    }

    next = minIdx + 1;
    prevPlus = minIdx;
    if (minIdx == 0) prevPlus = n;
    lastIdx = n - 1;
    if (minIdx == lastIdx) next = 0;
    ymin = P[minIdx * 2 + 1];
    startB = minIdx;
    endA = maxIdx;
    cross = (P[next * 2 + 1] - ymin) * (P[(prevPlus - 1) * 2] - P[minIdx * 2])
          - (P[(prevPlus - 1) * 2 + 1] - ymin) * (P[next * 2] - P[minIdx * 2]);

    if (cross < 1) {
        if (minIdx == lastIdx) { if (ymin == P[1]) startB = 0; }
        else if (ymin == P[minIdx * 2 + 3]) startB = minIdx + 1;
        if (startB != maxIdx) {
            cntB = 0; i = startB;
            do { i++; if (i == n) i = 0; cntB++; } while (i != maxIdx);
        }
        if (maxIdx == lastIdx) { if (P[maxIdx * 2 + 1] == P[1]) endA = 0; }
        else if (P[maxIdx * 2 + 1] == P[maxIdx * 2 + 3]) endA = maxIdx + 1;
        if (minIdx != endA) {
            cntA = 0; i = minIdx;
            do { i--; if (i == -1) i = lastIdx; cntA++; } while (i != endA);
        }
        A = (int32_t *)(uintptr_t)CALL_CDECL(0x54a1d0, (uint32_t)((cntA + 1) * 16));
        B = (int32_t *)(uintptr_t)CALL_CDECL(0x54a1d0, (uint32_t)((cntB + 1) * 16));
        QA = (int32_t *)(uintptr_t)CALL_CDECL(0x54a1d0, (uint32_t)((cntA + 1) * 16));
        QB = (int32_t *)(uintptr_t)CALL_CDECL(0x54a1d0, (uint32_t)((cntB + 1) * 16));
        if (startB != maxIdx) {
            i = startB; k = 0;
            do {
                nx = i + 1; if (nx == n) nx = 0;
                B[k * 4] = P[i * 2]; B[k * 4 + 1] = P[i * 2 + 1];
                B[k * 4 + 2] = P[nx * 2]; B[k * 4 + 3] = P[nx * 2 + 1];
                QB[k * 4] = Q[i * 2]; QB[k * 4 + 1] = Q[i * 2 + 1];
                QB[k * 4 + 2] = Q[nx * 2]; QB[k * 4 + 3] = Q[nx * 2 + 1];
                k++; i = nx;
            } while (nx != maxIdx);
        }
        if (minIdx != endA) {
            i = minIdx; k = 0;
            do {
                prv = i - 1; if (prv == -1) prv = lastIdx;
                A[k * 4] = P[i * 2]; A[k * 4 + 1] = P[i * 2 + 1];
                A[k * 4 + 2] = P[prv * 2]; A[k * 4 + 3] = P[prv * 2 + 1];
                QA[k * 4] = Q[i * 2]; QA[k * 4 + 1] = Q[i * 2 + 1];
                QA[k * 4 + 2] = Q[prv * 2]; QA[k * 4 + 3] = Q[prv * 2 + 1];
                k++; i = prv;
            } while (prv != endA);
        }
    } else {
        if (maxIdx == 0) { if (P[1] == P[n * 2 - 1]) endA = lastIdx; }
        else if (P[maxIdx * 2 + 1] == P[maxIdx * 2 - 1]) endA = maxIdx - 1;
        if (minIdx != endA) {
            cntA = 0; i = minIdx;
            do { i++; if (i == n) i = 0; cntA++; } while (i != endA);
        }
        if (minIdx == 0) { if (P[1] == P[n * 2 - 1]) startB = lastIdx; }
        else if (ymin == P[minIdx * 2 - 1]) startB = minIdx - 1;
        if (startB != maxIdx) {
            cntB = 0; i = startB;
            do { i--; if (i == -1) i = lastIdx; cntB++; } while (i != maxIdx);
        }
        A = (int32_t *)(uintptr_t)CALL_CDECL(0x54a1d0, (uint32_t)((cntA + 1) * 16));
        B = (int32_t *)(uintptr_t)CALL_CDECL(0x54a1d0, (uint32_t)((cntB + 1) * 16));
        QA = (int32_t *)(uintptr_t)CALL_CDECL(0x54a1d0, (uint32_t)((cntA + 1) * 16));
        QB = (int32_t *)(uintptr_t)CALL_CDECL(0x54a1d0, (uint32_t)((cntB + 1) * 16));
        if (minIdx != endA) {
            i = minIdx; k = 0;
            do {
                nx = i + 1; if (nx == n) nx = 0;
                A[k * 4] = P[i * 2]; A[k * 4 + 1] = P[i * 2 + 1];
                A[k * 4 + 2] = P[nx * 2]; A[k * 4 + 3] = P[nx * 2 + 1];
                QA[k * 4] = Q[i * 2]; QA[k * 4 + 1] = Q[i * 2 + 1];
                QA[k * 4 + 2] = Q[nx * 2]; QA[k * 4 + 3] = Q[nx * 2 + 1];
                k++; i = nx;
            } while (nx != endA);
        }
        if (startB != maxIdx) {
            i = startB; k = 0;
            do {
                prv = i - 1; if (prv == -1) prv = lastIdx;
                B[k * 4] = P[i * 2]; B[k * 4 + 1] = P[i * 2 + 1];
                B[k * 4 + 2] = P[prv * 2]; B[k * 4 + 3] = P[prv * 2 + 1];
                QB[k * 4] = Q[i * 2]; QB[k * 4 + 1] = Q[i * 2 + 1];
                QB[k * 4 + 2] = Q[prv * 2]; QB[k * 4 + 3] = Q[prv * 2 + 1];
                k++; i = prv;
            } while (prv != maxIdx);
        }
    }

    p = B + cntB * 4;
    p[0] = p[-4]; p[1] = p[-3]; p[2] = p[-2]; p[3] = p[-1];
    p = QB + cntB * 4;
    p[0] = p[-4]; p[1] = p[-3]; p[2] = p[-2]; p[3] = p[-1];
    p = A + cntA * 4;
    p[0] = p[-4]; p[1] = p[-3]; p[2] = p[-2]; p[3] = p[-1];
    p = QA + cntA * 4;
    p[0] = p[-4]; p[1] = p[-3]; p[2] = p[-2]; p[3] = p[-1];

    srcPitch = param_2[2];
    srcBase = (uint32_t)param_2[1];
    dstPitch = param_4[2];
    dstBase = (uint32_t)param_4[1];
    sub = ((param_10 & 0xff) != 0) ? 1 : 0;

    y = P[minIdx * 2 + 1];
    maxY2 = P[maxIdx * 2 + 1];
    if (param_9 != NULL) {
        clipL = shl20_431750(param_9[0]) + 0x80000;
        top = param_9[1];
        clipR = shl20_431750(param_9[2]) - 0x80000;
        bottom = param_9[3] - 1;
        if (bottom < y || maxY2 < top) goto done;
        if (y < top) {
            int32_t t = top - 1;
            int32_t dy, d, u0, v0;
            int32_t *e, *q;
            idxA = 1;
            if (1 < cntA) {
                int32_t j = 1; p = A + 3;
                for (;;) {
                    if (p[-2] <= t && t < *p) { idxA = j; break; }
                    j++; p += 4; idxA = j;
                    if (!(j < cntA)) break;
                }
            }
            idxB = 1;
            if (1 < cntB) {
                int32_t j = 1; p = B + 3;
                for (;;) {
                    if (p[-2] <= t && t < *p) { idxB = j; break; }
                    j++; p += 4; idxB = j;
                    if (!(j < cntB)) break;
                }
            }
            e = A + idxA * 4; q = QA + idxA * 4;
            dy = e[-1] - e[-3];
            stLx = dv_431750(shl20_431750(e[-2] - e[-4]), dy);
            u0 = q[-4];
            dy += (int32_t)sub;
            stLu = dv_431750(shl20_431750(q[-2] - u0), dy);
            v0 = q[-3];
            stLv = dv_431750(shl20_431750(q[-1] - v0), dy);
            d = t - e[-3];
            accLx = (uint32_t)d * stLx + 0x80000 + shl20_431750(e[-4]);
            accLu = (uint32_t)d * stLu + 0x80000 + shl20_431750(u0);
            accLv = (uint32_t)d * stLv + 0x80000 + shl20_431750(v0);

            e = B + idxB * 4; q = QB + idxB * 4;
            dy = e[-1] - e[-3];
            stRx = dv_431750(shl20_431750(e[-2] - e[-4]), dy);
            dy += (int32_t)sub;
            u0 = q[-4];
            stRu = dv_431750(shl20_431750(q[-2] - u0), dy);
            v0 = q[-3];
            stRv = dv_431750(shl20_431750(q[-1] - v0), dy);
            d = t - e[-3];
            accRx = stRx * (uint32_t)d + 0x80000 + shl20_431750(e[-4]);
            accRu = stRu * (uint32_t)d + 0x80000 + shl20_431750(u0);
            accRv = stRv * (uint32_t)d + 0x80000 + shl20_431750(v0);
            y = top;
        }
        if (bottom < maxY2) maxY2 = bottom;
    }

    if (y <= maxY2) {
        int32_t *curA = A + idxA * 4;
        int32_t *curB = B + idxB * 4;
        int32_t *qA = QA + idxA * 4 - 3;
        int32_t *qB = QB + idxB * 4 - 3;
        int32_t *pb = curB - 4;
        int32_t *pa = curA - 4;
        uint32_t rowDst = (uint32_t)y * (uint32_t)dstPitch + dstBase;
        uint32_t dU, dV;
        do {
            int32_t *newA, *newB;
            uint32_t srcPtr, base;
            int32_t left, right, u, v, d2;
            uint32_t iU, iV;
            int32_t xl, xr;
            int skip = 0;

            if (curA[1] == y) {
                newA = pa + 4;
                accLx = shl20_431750(pa[4]) + 0x80000;
                curA = pa + 8;
                stLx = dv_431750(shl20_431750(pa[6] - pa[4]), pa[7] - pa[5]);
                v = qA[4];
                u = *(int32_t *)((uintptr_t)QA + ((uintptr_t)newA - (uintptr_t)A));
                accLu = shl20_431750(u) + 0x80000;
                accLv = shl20_431750(v) + 0x80000;
                d2 = (pa[7] - pa[5]) + (int32_t)sub;
                stLu = dv_431750(shl20_431750(qA[5] - u), d2);
                stLv = dv_431750(shl20_431750(qA[6] - v), d2);
                srcPtr = srcBase + (uint32_t)v * (uint32_t)srcPitch + (uint32_t)u * 2;
                qA += 4;
            } else {
                accLx += stLx; accLu += stLu; accLv += stLv;
                srcPtr = srcBase + (uint32_t)sar20_431750(accLv) * (uint32_t)srcPitch + (uint32_t)sar20_431750(accLu) * 2;
                newA = pa;
            }
            base = srcPtr;

            if (curB[1] == y) {
                newB = pb + 4;
                accRx = shl20_431750(pb[4]) + 0x80000;
                curB = pb + 8;
                stRx = dv_431750(shl20_431750(pb[6] - pb[4]), pb[7] - pb[5]);
                u = *(int32_t *)((uintptr_t)QB + ((uintptr_t)newB - (uintptr_t)B));
                accRu = shl20_431750(u) + 0x80000;
                v = qB[4];
                accRv = shl20_431750(v) + 0x80000;
                d2 = (pb[7] - pb[5]) + (int32_t)sub;
                stRu = dv_431750(shl20_431750(qB[5] - u), d2);
                stRv = dv_431750(shl20_431750(qB[6] - v), d2);
                qB += 4;
            } else {
                accRx += stRx; accRu += stRu; accRv += stRv;
                newB = pb;
            }

            right = sar20_431750(accRx);
            left = sar20_431750(accLx);
            if (right - left == 0) {
                dV = 0; dU = 0;
            } else {
                int32_t len = (right - left) + (int32_t)sub;
                dU = dv_431750((accRu & 0xfff00000u) - shl20_431750(sar20_431750(accLu)), len);
                dV = dv_431750((accRv & 0xfff00000u) - shl20_431750(sar20_431750(accLv)), len);
            }
            iU = 0; iV = 0;
            xl = left; xr = right;
            if (param_9 != NULL) {
                if (!((int32_t)accLx <= (int32_t)clipR && (int32_t)clipL <= (int32_t)accRx)) {
                    skip = 1;
                } else {
                    if ((int32_t)accLx < (int32_t)clipL) {
                        int32_t df = sar20_431750(clipL - accLx);
                        xl = param_9[0];
                        iV = (uint32_t)df * dV;
                        iU = (uint32_t)df * dU;
                        srcPtr += (uint32_t)sar20_431750(iU) * 2 + (uint32_t)sar20_431750(iV) * (uint32_t)srcPitch;
                    }
                    if ((int32_t)clipR < (int32_t)accRx) xr = param_9[2] - 1;
                }
            }
            if (!skip && xl <= xr) {
                int32_t cnt = xr - xl + 1;
                uint32_t dst = rowDst + (uint32_t)xl * 2;
                do {
                    uint16_t s = *(uint16_t *)(uintptr_t)srcPtr;
                    if (s != (uint16_t)param_5) {
                        uint16_t dpx = *(uint16_t *)(uintptr_t)dst;
                        if (dpx != s) {
                            uint32_t hi = (param_6 & 0xf0) << 12;
                            uint16_t *tbl = (uint16_t *)(uintptr_t)0x62ee04;
                            *(uint16_t *)(uintptr_t)dst = (uint16_t)(tbl[(hi ^ 0xf0000) + dpx] + tbl[s + hi]);
                        }
                    }
                    iU += dU;
                    iV += dV;
                    dst += 2;
                    srcPtr = base + (uint32_t)sar20_431750(iU) * 2 + (uint32_t)sar20_431750(iV) * (uint32_t)srcPitch;
                    cnt--;
                } while (cnt != 0);
            }
            rowDst += (uint32_t)dstPitch;
            y++;
            pb = newB;
            pa = newA;
        } while (y <= maxY2);
    }

done:
    CALL_CDECL(0x54a2d0, (uint32_t)(uintptr_t)A);
    CALL_CDECL(0x54a2d0, (uint32_t)(uintptr_t)B);
    CALL_CDECL(0x54a2d0, (uint32_t)(uintptr_t)QA);
    CALL_CDECL(0x54a2d0, (uint32_t)(uintptr_t)QB);
    return 0;
}
