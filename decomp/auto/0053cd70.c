#include "../decomp.h"

#define SHL20_53CD70(x) ((int32_t)((uint32_t)(x) << 20))
#define MUL_53CD70(a, b) ((int32_t)((uint32_t)(a) * (uint32_t)(b)))

static int32_t Div20_53cd70(int32_t a, int32_t b) {
    return SHL20_53CD70(a) / b;
}

static void EdgeFill_53cd70(int32_t *pt, int32_t *uv, int32_t *dp, int32_t *dt,
                            int32_t cur, int32_t end, int32_t n, int forward) {
    do {
        int32_t nx;
        if (forward) {
            nx = cur + 1;
            if (nx == n) nx = 0;
        } else {
            nx = cur - 1;
            if (nx == -1) nx = n - 1;
        }
        dp[0] = pt[cur * 2];
        dp[1] = pt[cur * 2 + 1];
        dp[2] = pt[nx * 2];
        dp[3] = pt[nx * 2 + 1];
        dt[0] = uv[cur * 2];
        dt[1] = uv[cur * 2 + 1];
        dt[2] = uv[nx * 2];
        dt[3] = uv[nx * 2 + 1];
        dp += 4;
        dt += 4;
        cur = nx;
    } while (cur != end);
}

static void Sentinel_53cd70(int32_t *base, int32_t cnt) {
    int32_t *d = base + cnt * 4;
    d[0] = d[-4];
    d[1] = d[-3];
    d[2] = d[-2];
    d[3] = d[-1];
}

/* scanline texture-mapped polygon blit (16bpp) with optional clip rect */
GAME_FN(0x53cd70, CDECLCALL, uint32_t, sub_53cd70, (uint32_t p1, int32_t *p2, uint32_t p3, int32_t *p4, uint32_t p5, int32_t *uv, int32_t *pt, int32_t *rect, uint32_t p9, int32_t n)) {
    int32_t minIdx = 0, maxIdx = 0, i, k;
    int32_t minX, minY, maxX, maxY;
    int32_t last, prev, next, cross;
    int32_t cntA = 0, cntB = 0, endA, startB;
    int32_t *A, *B, *C, *D;
    int32_t flag, srcPitch, srcBase, dstStride;
    int32_t curY, yEnd;
    int32_t xl = 0, dxl = 0, ul = 0, dul = 0, vl = 0, dvl = 0;
    int32_t xr = 0, dxr = 0, ur = 0, dur = 0, vr = 0, dvr = 0;
    int32_t idxA = 0, idxB = 0;
    int32_t clipL = 0, clipR = 0;
    uint32_t dstRow;

    if (rect == NULL) rect = p4 + 3;

    minX = pt[0]; minY = pt[1]; maxX = minX; maxY = minY;
    for (i = 1; i < n; i++) {
        int32_t x = pt[i * 2], y = pt[i * 2 + 1];
        if (y < minY) {
            minX = x; minY = y; minIdx = i;
        } else if (y == minY && x < minX) {
            minX = x; minY = y; minIdx = i;
        } else if (maxY < y || (maxY == y && maxX < x)) {
            maxX = x; maxY = y; maxIdx = i;
        }
    }

    last = n - 1;
    prev = minIdx - 1;
    if (minIdx == 0) prev = n - 1;
    next = minIdx + 1;
    if (minIdx == last) next = 0;
    endA = maxIdx;
    startB = minIdx;

    cross = MUL_53CD70(pt[next * 2 + 1] - minY, pt[prev * 2] - pt[minIdx * 2])
          - MUL_53CD70(pt[prev * 2 + 1] - minY, pt[next * 2] - pt[minIdx * 2]);

    if (cross < 1) {
        if (minIdx == last) {
            if (minY == pt[1]) startB = 0;
        } else if (minY == pt[minIdx * 2 + 3]) {
            startB = minIdx + 1;
        }
        if (startB != maxIdx) {
            cntB = 0;
            k = startB;
            do {
                k++;
                if (k == n) k = 0;
                cntB++;
            } while (k != maxIdx);
        }
        if (maxIdx == last) {
            if (pt[maxIdx * 2 + 1] == pt[1]) endA = 0;
        } else if (pt[maxIdx * 2 + 1] == pt[maxIdx * 2 + 3]) {
            endA = maxIdx + 1;
        }
        if (minIdx != endA) {
            cntA = 0;
            k = minIdx;
            do {
                k--;
                if (k == -1) k = last;
                cntA++;
            } while (k != endA);
        }
        A = (int32_t *)CALL_CDECL(0x54a1d0, (cntA + 1) * 16);
        B = (int32_t *)CALL_CDECL(0x54a1d0, (cntB + 1) * 16);
        C = (int32_t *)CALL_CDECL(0x54a1d0, (cntA + 1) * 16);
        D = (int32_t *)CALL_CDECL(0x54a1d0, (cntB + 1) * 16);
        if (startB != maxIdx)
            EdgeFill_53cd70(pt, uv, B, D, startB, maxIdx, n, 1);
        if (minIdx != endA)
            EdgeFill_53cd70(pt, uv, A, C, minIdx, endA, n, 0);
    } else {
        if (maxIdx == 0) {
            if (pt[1] == pt[n * 2 - 1]) endA = last;
        } else if (pt[maxIdx * 2 + 1] == pt[maxIdx * 2 - 1]) {
            endA = maxIdx - 1;
        }
        if (minIdx != endA) {
            cntA = 0;
            k = minIdx;
            do {
                k++;
                if (k == n) k = 0;
                cntA++;
            } while (k != endA);
        }
        if (minIdx == 0) {
            if (pt[1] == pt[n * 2 - 1]) startB = last;
        } else if (minY == pt[minIdx * 2 - 1]) {
            startB = minIdx - 1;
        }
        if (startB != maxIdx) {
            cntB = 0;
            k = startB;
            do {
                k--;
                if (k == -1) k = last;
                cntB++;
            } while (k != maxIdx);
        }
        A = (int32_t *)CALL_CDECL(0x54a1d0, (cntA + 1) * 16);
        B = (int32_t *)CALL_CDECL(0x54a1d0, (cntB + 1) * 16);
        C = (int32_t *)CALL_CDECL(0x54a1d0, (cntA + 1) * 16);
        D = (int32_t *)CALL_CDECL(0x54a1d0, (cntB + 1) * 16);
        if (minIdx != endA)
            EdgeFill_53cd70(pt, uv, A, C, minIdx, endA, n, 1);
        if (startB != maxIdx)
            EdgeFill_53cd70(pt, uv, B, D, startB, maxIdx, n, 0);
    }

    Sentinel_53cd70(B, cntB);
    Sentinel_53cd70(D, cntB);
    Sentinel_53cd70(A, cntA);
    Sentinel_53cd70(C, cntA);

    srcPitch = p2[2];
    srcBase = p2[1];
    dstStride = p4[2];
    flag = ((p9 & 0xff) != 0) ? 1 : 0;

    if (rect == NULL) {
        curY = pt[minIdx * 2 + 1];
        yEnd = pt[maxIdx * 2 + 1];
    } else {
        int32_t top, bottom, ymin, ymax;
        clipL = SHL20_53CD70(rect[0]) + 0x80000;
        top = rect[1];
        clipR = SHL20_53CD70(rect[2]) - 0x80000;
        bottom = rect[3] - 1;
        ymin = pt[minIdx * 2 + 1];
        ymax = pt[maxIdx * 2 + 1];
        if (bottom < ymin || ymax < top) {
            CALL_CDECL(0x54a2d0, A);
            CALL_CDECL(0x54a2d0, B);
            CALL_CDECL(0x54a2d0, C);
            CALL_CDECL(0x54a2d0, D);
            return 0;
        }
        curY = ymin;
        if (top > ymin) {
            int32_t t = top - 1;
            int32_t *p;
            int32_t *ae, *ce, *be, *de;
            int32_t ys, ye, xs, xe, us, ue, vs, ve, d, dy;
            curY = top;

            idxA = 1;
            if (cntA > 1) {
                p = A + 3;
                k = 1;
                for (;;) {
                    if (!(p[-2] > t) && t < p[0]) break;
                    k++;
                    p += 4;
                    if (!(k < cntA)) break;
                }
                idxA = k;
            }
            idxB = 1;
            if (cntB > 1) {
                p = B + 3;
                k = 1;
                for (;;) {
                    if (!(p[-2] > t) && t < p[0]) break;
                    k++;
                    p += 4;
                    if (!(k < cntB)) break;
                }
                idxB = k;
            }

            ae = A + idxA * 4;
            ce = C + idxA * 4;
            xs = ae[-4]; ys = ae[-3]; xe = ae[-2]; ye = ae[-1];
            dxl = Div20_53cd70(xe - xs, ye - ys);
            us = ce[-4]; vs = ce[-3]; ue = ce[-2]; ve = ce[-1];
            d = (ye - ys) + flag;
            dul = Div20_53cd70(ue - us, d);
            dvl = Div20_53cd70(ve - vs, d);
            dy = t - ys;
            xl = MUL_53CD70(dy, dxl) + SHL20_53CD70(xs) + 0x80000;
            ul = MUL_53CD70(dy, dul) + SHL20_53CD70(us) + 0x80000;
            vl = MUL_53CD70(dy, dvl) + SHL20_53CD70(vs) + 0x80000;

            be = B + idxB * 4;
            de = D + idxB * 4;
            xs = be[-4]; ys = be[-3]; xe = be[-2]; ye = be[-1];
            dxr = Div20_53cd70(xe - xs, ye - ys);
            d = (ye - ys) + flag;
            us = de[-4]; vs = de[-3]; ue = de[-2]; ve = de[-1];
            dur = Div20_53cd70(ue - us, d);
            dvr = Div20_53cd70(ve - vs, d);
            dy = t - ys;
            xr = MUL_53CD70(dy, dxr) + SHL20_53CD70(xs) + 0x80000;
            ur = MUL_53CD70(dy, dur) + SHL20_53CD70(us) + 0x80000;
            vr = MUL_53CD70(dy, dvr) + SHL20_53CD70(vs) + 0x80000;
        }
        yEnd = ymax;
        if (yEnd > bottom) yEnd = bottom;
    }

    dstRow = (uint32_t)(MUL_53CD70(curY, dstStride) + p4[1]);

    if (curY <= yEnd) {
        int32_t *pA = A + idxA * 4, *eA = pA - 4;
        int32_t *pC = C + idxA * 4 - 3;
        int32_t *pB = B + idxB * 4, *eB = pB - 4;
        int32_t *pD = D + idxB * 4 - 3;
        do {
            uint32_t rowSrc, srcPtr;
            int32_t xL, xR, width, duStep, dvStep, vAcc, uAcc, xs, xe, cnt;
            int skip = 0;

            if (pA[1] == curY) {
                int32_t x0, dy, us, vs, d;
                eA += 4;
                pC += 4;
                x0 = eA[0];
                xl = SHL20_53CD70(x0) + 0x80000;
                dy = eA[3] - eA[1];
                pA = eA + 4;
                dxl = Div20_53cd70(eA[2] - x0, dy);
                us = pC[-1];
                vs = pC[0];
                ul = SHL20_53CD70(us) + 0x80000;
                vl = SHL20_53CD70(vs) + 0x80000;
                d = dy + flag;
                dul = Div20_53cd70(pC[1] - us, d);
                dvl = Div20_53cd70(pC[2] - vs, d);
                rowSrc = (uint32_t)srcBase + (uint32_t)MUL_53CD70(vs, srcPitch) + (uint32_t)us * 2;
            } else {
                xl += dxl;
                vl += dvl;
                ul += dul;
                rowSrc = (uint32_t)srcBase + (uint32_t)MUL_53CD70(vl >> 20, srcPitch) + (uint32_t)(ul >> 20) * 2;
            }

            if (pB[1] == curY) {
                int32_t x0, dy, us, vs, d;
                eB += 4;
                pD += 4;
                x0 = eB[0];
                xr = SHL20_53CD70(x0) + 0x80000;
                dy = eB[3] - eB[1];
                pB = eB + 4;
                dxr = Div20_53cd70(eB[2] - x0, dy);
                us = pD[-1];
                ur = SHL20_53CD70(us) + 0x80000;
                vs = pD[0];
                vr = SHL20_53CD70(vs) + 0x80000;
                d = dy + flag;
                dur = Div20_53cd70(pD[1] - us, d);
                dvr = Div20_53cd70(pD[2] - vs, d);
            } else {
                xr += dxr;
                ur += dur;
                vr += dvr;
            }

            xR = xr >> 20;
            xL = xl >> 20;
            width = xR - xL;
            if (width == 0) {
                duStep = 0;
                dvStep = 0;
            } else {
                int32_t w = width + flag;
                duStep = ((int32_t)((uint32_t)ur & 0xfff00000u) - SHL20_53CD70(ul >> 20)) / w;
                dvStep = ((int32_t)((uint32_t)vr & 0xfff00000u) - SHL20_53CD70(vl >> 20)) / w;
            }

            srcPtr = rowSrc;
            vAcc = 0;
            uAcc = 0;
            xs = xL;
            xe = xR;
            if (rect != NULL) {
                if (clipR < xl || xr < clipL) {
                    skip = 1;
                } else {
                    if (clipL > xl) {
                        int32_t n2;
                        xs = rect[0];
                        n2 = (clipL - xl) >> 20;
                        vAcc = MUL_53CD70(n2, dvStep);
                        uAcc = MUL_53CD70(n2, duStep);
                        srcPtr = rowSrc + (uint32_t)MUL_53CD70(vAcc >> 20, srcPitch) + (uint32_t)(uAcc >> 20) * 2;
                    }
                    if (xr > clipR) xe = rect[2] - 1;
                }
            }

            if (!skip && xs <= xe) {
                uint32_t dst = dstRow + (uint32_t)xs * 2;
                cnt = xe - xs + 1;
                do {
                    *(uint16_t *)dst = *(uint16_t *)srcPtr;
                    vAcc += dvStep;
                    uAcc += duStep;
                    srcPtr = rowSrc + (uint32_t)MUL_53CD70(vAcc >> 20, srcPitch) + (uint32_t)(uAcc >> 20) * 2;
                    dst += 2;
                    cnt--;
                } while (cnt != 0);
            }

            dstRow += (uint32_t)dstStride;
            curY++;
        } while (curY <= yEnd);
    }

    CALL_CDECL(0x54a2d0, A);
    CALL_CDECL(0x54a2d0, B);
    CALL_CDECL(0x54a2d0, C);
    CALL_CDECL(0x54a2d0, D);
    return 0;
}
