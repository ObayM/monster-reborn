#include "../decomp.h"

#define SH20_52c230(a) ((int32_t)((uint32_t)(a) << 20))
#define PIX_52c230(v) ((int16_t *)(uintptr_t)(uint32_t)(v))

static void EdgeCopy_52c230(int32_t *q, int32_t *r, int32_t *P, int32_t *T, int32_t i, int32_t j) {
    q[0] = P[i * 2];
    q[1] = P[i * 2 + 1];
    q[2] = P[j * 2];
    q[3] = P[j * 2 + 1];
    r[0] = T[i * 2];
    r[1] = T[i * 2 + 1];
    r[2] = T[j * 2];
    r[3] = T[j * 2 + 1];
}

static void EdgeDup_52c230(int32_t *q) {
    q[0] = q[-4];
    q[1] = q[-3];
    q[2] = q[-2];
    q[3] = q[-1];
}

/* scanline-fills a textured convex polygon (vertices P, uv T) into a 16-bit surface with colorkey and optional clip rect */
GAME_FN(0x52c230, CDECLCALL, uint32_t, Poly_DrawTextured_52c230, (uint32_t param_1, int32_t *param_2, uint32_t param_3, int32_t *param_4, int32_t param_5, int32_t *T, int32_t *P, int32_t *param_8, uint32_t param_9, int32_t n)) {
    int32_t minI = 0, maxI = 0;
    int32_t minX, minY, maxX, maxY;
    int32_t i, j, last, a, b, minYv;
    int32_t loc80, loc8c, cnt84 = 0, cnt90 = 0;
    int32_t *b6c, *b70, *b7c, *b74;
    int32_t sz1, sz2, cross;
    int32_t *q, *r;

    if (param_8 == 0) param_8 = param_4 + 3;

    minX = P[0]; minY = P[1];
    maxX = minX; maxY = minY;
    for (i = 1; i < n; i++) {
        int32_t x = P[i * 2], y = P[i * 2 + 1];
        if (y < minY) {
            minY = y; minI = i; minX = x;
        } else if (y == minY && x < minX) {
            minY = y; minI = i; minX = x;
        } else if (maxY < y || (maxY == y && maxX < x)) {
            maxX = x; maxY = y; maxI = i;
        }
    }

    a = minI + 1;
    b = minI;
    if (minI == 0) b = n;
    last = n - 1;
    if (minI == last) a = 0;
    minYv = P[minI * 2 + 1];
    loc80 = minI;
    loc8c = maxI;

    cross = (P[a * 2 + 1] - minYv) * (P[(b - 1) * 2] - P[minI * 2])
          - (P[(b - 1) * 2 + 1] - minYv) * (P[a * 2] - P[minI * 2]);

    if (cross < 1) {
        if (minI == last) {
            if (minYv == P[1]) loc80 = 0;
        } else if (minYv == P[minI * 2 + 3]) {
            loc80 = minI + 1;
        }
        if (loc80 != maxI) {
            cnt90 = 0;
            i = loc80;
            do {
                i++;
                if (i == n) i = 0;
                cnt90++;
            } while (i != maxI);
        }
        if (maxI == last) {
            if (P[maxI * 2 + 1] == P[1]) loc8c = 0;
        } else if (P[maxI * 2 + 1] == P[maxI * 2 + 3]) {
            loc8c = maxI + 1;
        }
        if (minI != loc8c) {
            cnt84 = 0;
            i = minI;
            do {
                i--;
                if (i == -1) i = last;
                cnt84++;
            } while (i != loc8c);
        }
        sz1 = (cnt84 + 1) * 0x10;
        b6c = (int32_t *)CALL_CDECL(0x54a1d0, sz1);
        sz2 = (cnt90 + 1) * 0x10;
        b70 = (int32_t *)CALL_CDECL(0x54a1d0, sz2);
        b7c = (int32_t *)CALL_CDECL(0x54a1d0, sz1);
        b74 = (int32_t *)CALL_CDECL(0x54a1d0, sz2);
        if (loc80 != maxI) {
            q = b70; r = b74;
            i = loc80;
            do {
                j = i + 1;
                if (j == n) j = 0;
                EdgeCopy_52c230(q, r, P, T, i, j);
                q += 4; r += 4;
                i = j;
            } while (j != maxI);
        }
        if (minI != loc8c) {
            q = b6c; r = b7c;
            i = minI;
            do {
                j = i - 1;
                if (j == -1) j = last;
                EdgeCopy_52c230(q, r, P, T, i, j);
                q += 4; r += 4;
                i = j;
            } while (j != loc8c);
        }
    } else {
        if (maxI == 0) {
            if (P[1] == P[n * 2 - 1]) loc8c = last;
        } else if (P[maxI * 2 + 1] == P[maxI * 2 - 1]) {
            loc8c = maxI - 1;
        }
        if (minI != loc8c) {
            cnt84 = 0;
            i = minI;
            do {
                i++;
                if (i == n) i = 0;
                cnt84++;
            } while (i != loc8c);
        }
        if (minI == 0) {
            if (P[1] == P[n * 2 - 1]) loc80 = last;
        } else if (minYv == P[minI * 2 - 1]) {
            loc80 = minI - 1;
        }
        if (loc80 != maxI) {
            cnt90 = 0;
            i = loc80;
            do {
                i--;
                if (i == -1) i = last;
                cnt90++;
            } while (i != maxI);
        }
        sz1 = (cnt84 + 1) * 0x10;
        b6c = (int32_t *)CALL_CDECL(0x54a1d0, sz1);
        sz2 = (cnt90 + 1) * 0x10;
        b70 = (int32_t *)CALL_CDECL(0x54a1d0, sz2);
        b7c = (int32_t *)CALL_CDECL(0x54a1d0, sz1);
        b74 = (int32_t *)CALL_CDECL(0x54a1d0, sz2);
        if (minI != loc8c) {
            q = b6c; r = b7c;
            i = minI;
            do {
                j = i + 1;
                if (j == n) j = 0;
                EdgeCopy_52c230(q, r, P, T, i, j);
                q += 4; r += 4;
                i = j;
            } while (j != loc8c);
        }
        if (loc80 != maxI) {
            q = b70; r = b74;
            i = loc80;
            do {
                j = i - 1;
                if (j == -1) j = last;
                EdgeCopy_52c230(q, r, P, T, i, j);
                q += 4; r += 4;
                i = j;
            } while (j != maxI);
        }
    }

    EdgeDup_52c230(b70 + cnt90 * 4);
    EdgeDup_52c230(b74 + cnt90 * 4);
    EdgeDup_52c230(b6c + cnt84 * 4);
    EdgeDup_52c230(b7c + cnt84 * 4);

    {
        int32_t stride = param_2[2];
        int32_t dstride = param_4[2];
        uint32_t base = (uint32_t)param_2[1];
        uint32_t uv4 = ((uint8_t)param_9) != 0;
        int32_t li = 0, ri = 0;
        int32_t xl = 0, ul = 0, vl = 0, dxl = 0, dul = 0, dvl = 0;
        int32_t xr = 0, ur = 0, vr = 0, dxr = 0, dur = 0, dvr = 0;
        int32_t clipL = 0, clipR = 0, curY, endY;
        uint32_t pix = 0;
        uint32_t rowptr;

        if (param_8 == 0) {
            endY = P[maxI * 2 + 1];
            curY = P[minI * 2 + 1];
        } else {
            int32_t top, bot, y0;
            clipL = SH20_52c230(param_8[0]) + 0x80000;
            endY = P[maxI * 2 + 1];
            top = param_8[1];
            clipR = SH20_52c230(param_8[2]) - 0x80000;
            bot = param_8[3] - 1;
            y0 = P[minI * 2 + 1];
            if (bot < y0 || endY < top) {
                CALL_CDECL(0x54a2d0, b6c);
                CALL_CDECL(0x54a2d0, b70);
                CALL_CDECL(0x54a2d0, b7c);
                CALL_CDECL(0x54a2d0, b74);
                return 0;
            }
            if (y0 < top) {
                int32_t yy = top - 1;
                int32_t k, dy, dd, u0, v0, dy2;
                int32_t *p, *e, *f;
                li = 1;
                if (1 < cnt84) {
                    k = 1;
                    p = b6c + 3;
                    do {
                        if (p[-2] <= yy) {
                            li = k;
                            if (yy < *p) break;
                        }
                        k++;
                        p += 4;
                        li = k;
                    } while (k < cnt84);
                }
                ri = 1;
                if (1 < cnt90) {
                    k = 1;
                    p = b70 + 3;
                    do {
                        if (p[-2] <= yy) {
                            ri = k;
                            if (yy < *p) break;
                        }
                        k++;
                        p += 4;
                        ri = k;
                    } while (k < cnt90);
                }
                e = b6c + li * 4 - 4;
                f = b7c + li * 4 - 4;
                dy = e[3] - e[1];
                dxl = SH20_52c230(e[2] - e[0]) / dy;
                u0 = f[0];
                dy2 = dy + (int32_t)uv4;
                dul = SH20_52c230(f[2] - u0) / dy2;
                v0 = f[1];
                dvl = SH20_52c230(f[3] - v0) / dy2;
                dd = yy - e[1];
                xl = (int32_t)((uint32_t)(dd * dxl) + 0x80000u + (uint32_t)SH20_52c230(e[0]));
                ul = (int32_t)((uint32_t)(dd * dul) + 0x80000u + (uint32_t)SH20_52c230(u0));
                vl = (int32_t)((uint32_t)(dd * dvl) + 0x80000u + (uint32_t)SH20_52c230(v0));

                e = b70 + ri * 4 - 4;
                f = b74 + ri * 4 - 4;
                dy = e[3] - e[1];
                dxr = SH20_52c230(e[2] - e[0]) / dy;
                dy2 = dy + (int32_t)uv4;
                u0 = f[0];
                dur = SH20_52c230(f[2] - u0) / dy2;
                v0 = f[1];
                dvr = SH20_52c230(f[3] - v0) / dy2;
                dd = yy - e[1];
                xr = (int32_t)((uint32_t)(dxr * dd) + 0x80000u + (uint32_t)SH20_52c230(e[0]));
                ur = (int32_t)((uint32_t)(dur * dd) + 0x80000u + (uint32_t)SH20_52c230(u0));
                vr = (int32_t)((uint32_t)(dvr * dd) + 0x80000u + (uint32_t)SH20_52c230(v0));
                y0 = top;
            }
            curY = y0;
            if (bot < endY) endY = bot;
        }

        rowptr = (uint32_t)(curY * dstride + param_4[1]);
        if (curY <= endY) {
            int32_t *lp = b6c + li * 4;
            int32_t *rp = b70 + ri * 4;
            int32_t *rt = b74 + ri * 4 - 3;
            int32_t *lt = b7c + li * 4 - 3;
            int32_t *p5 = lp - 4;
            int32_t *p15 = rp - 4;
            int32_t *p14, *p16;
            do {
                uint32_t rowbase;
                int32_t xs, xe, iVar10, iVar11, du, dv;
                int doRow = 1;

                if (lp[1] == curY) {
                    int32_t t0, t1, dyy;
                    p14 = p5 + 4;
                    xl = SH20_52c230(p5[4]) + 0x80000;
                    lp = p5 + 8;
                    t1 = lt[4];
                    dxl = SH20_52c230(p5[6] - p5[4]) / (p5[7] - p5[5]);
                    t0 = b7c[p14 - b6c];
                    ul = SH20_52c230(t0) + 0x80000;
                    vl = SH20_52c230(t1) + 0x80000;
                    dyy = (p5[7] - p5[5]) + (int32_t)uv4;
                    dul = SH20_52c230(lt[5] - t0) / dyy;
                    dvl = SH20_52c230(lt[6] - t1) / dyy;
                    pix = base + (uint32_t)(t1 * stride) + (uint32_t)(t0 * 2);
                    lt += 4;
                } else {
                    xl = (int32_t)((uint32_t)xl + (uint32_t)dxl);
                    ul = (int32_t)((uint32_t)ul + (uint32_t)dul);
                    vl = (int32_t)((uint32_t)vl + (uint32_t)dvl);
                    pix = base + (uint32_t)((vl >> 20) * stride) + (uint32_t)((ul >> 20) * 2);
                    p14 = p5;
                }
                rowbase = pix;

                if (rp[1] == curY) {
                    int32_t t0, t1, dyy;
                    p16 = p15 + 4;
                    rp = p15 + 8;
                    dxr = SH20_52c230(p15[6] - *p16) / (p15[7] - p15[5]);
                    t0 = b74[p16 - b70];
                    t1 = rt[4];
                    xr = SH20_52c230(*p16) + 0x80000;
                    ur = SH20_52c230(t0) + 0x80000;
                    vr = SH20_52c230(t1) + 0x80000;
                    dyy = (p15[7] - p15[5]) + (int32_t)uv4;
                    dur = SH20_52c230(rt[5] - t0) / dyy;
                    dvr = SH20_52c230(rt[6] - t1) / dyy;
                    rt += 4;
                } else {
                    ur = (int32_t)((uint32_t)ur + (uint32_t)dur);
                    xr = (int32_t)((uint32_t)xr + (uint32_t)dxr);
                    vr = (int32_t)((uint32_t)vr + (uint32_t)dvr);
                    p16 = p15;
                }

                xe = xr >> 20;
                xs = xl >> 20;
                if (xe - xs == 0) {
                    du = 0;
                    dv = 0;
                } else {
                    int32_t dd = (int32_t)uv4 + (xe - xs);
                    du = (int32_t)(((uint32_t)ur & 0xfff00000u) - (uint32_t)SH20_52c230(ul >> 20)) / dd;
                    dv = (int32_t)(((uint32_t)vr & 0xfff00000u) - (uint32_t)SH20_52c230(vl >> 20)) / dd;
                }
                iVar10 = 0;
                iVar11 = 0;

                if (param_8 == 0) {
                    /* no clip */
                } else if (xl <= clipR && clipL <= xr) {
                    if (xl < clipL) {
                        xs = param_8[0];
                        iVar11 = (clipL - xl) >> 20;
                        iVar10 = (int32_t)((uint32_t)iVar11 * (uint32_t)dv);
                        iVar11 = (int32_t)((uint32_t)iVar11 * (uint32_t)du);
                        pix = pix + (uint32_t)((iVar11 >> 20) * 2) + (uint32_t)((iVar10 >> 20) * stride);
                    }
                    if (clipR < xr) {
                        xe = param_8[2] - 1;
                    }
                } else {
                    doRow = 0;
                }

                if (doRow && xs <= xe) {
                    int32_t cnt = (xe - xs) + 1;
                    uint32_t dst = rowptr + (uint32_t)(xs * 2);
                    do {
                        if (*PIX_52c230(pix) != (int16_t)param_5) {
                            *PIX_52c230(dst) = *PIX_52c230(pix);
                        }
                        iVar10 = (int32_t)((uint32_t)iVar10 + (uint32_t)dv);
                        iVar11 = (int32_t)((uint32_t)iVar11 + (uint32_t)du);
                        pix = rowbase + (uint32_t)((iVar11 >> 20) * 2) + (uint32_t)((iVar10 >> 20) * stride);
                        dst += 2;
                        cnt--;
                    } while (cnt != 0);
                }

                rowptr += (uint32_t)dstride;
                curY++;
                p5 = p14;
                p15 = p16;
            } while (curY <= endY);
        }
    }

    CALL_CDECL(0x54a2d0, b6c);
    CALL_CDECL(0x54a2d0, b70);
    CALL_CDECL(0x54a2d0, b7c);
    CALL_CDECL(0x54a2d0, b74);
    return 0;
}
