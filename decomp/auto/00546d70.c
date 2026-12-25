#include "../decomp.h"

/* builds the colour lookup tables (multiply/divide byte tables and 5-5-5/5-6-5 style short tables) */
GAME_FN(0x546d70, CDECLCALL, void, Blit_BuildColorTables, (void)) {
    uint8_t *A = (uint8_t *)ADDR(Pixel_MulTable);
    uint8_t *C = (uint8_t *)ADDR(Pixel_DiffTable);
    uint8_t *D = (uint8_t *)ADDR(Pixel_InverseTable);
    int i, k, m, e;

    for (i = 0; i < 256; i++) {
        int ecx = 0;
        int esi = 255 * i;
        for (k = 0; k < 256; k++) {
            uint8_t v = (uint8_t)(ecx / 255);
            A[i + 0x100 * k] = v;
            C[i + 0x200 * k] = v;
            D[i + 0x100 * k] = (uint8_t)(esi / 255);
            esi += -i;
            ecx += i;
        }
    }

    for (i = 1; i < 256; i++) {
        int eax = 0;
        uint8_t *p = A + i;
        do {
            uint8_t b = *p;
            int idx = eax - i;
            eax += 0x200;
            p += 0x100;
            C[idx] = (uint8_t)(~b + 1);
        } while (eax < 0x20000);
    }

    {
        int16_t *p = (int16_t *)ADDR(Pixel_Scale565);
        int j = 0;
        do {
            int c = 0;
            int cnt = 0x20;
            do {
                int hi = (c / 15) << 6;
                int b = 0;
                int cnt2 = 0x40;
                do {
                    int mid = (((b / 15) + hi) << 5);
                    e = 0;
                    for (m = 0; m < 0x20; m++) {
                        *p++ = (int16_t)(e / 15 + mid);
                        e += j;
                    }
                    b += j;
                    cnt2--;
                } while (cnt2 != 0);
                c += j;
                cnt--;
            } while (cnt != 0);
            j++;
        } while ((int32_t)(uintptr_t)p < ADDR(Pixel_Scale555));
    }

    {
        int16_t *base = (int16_t *)ADDR(Pixel_ColorTable);
        int j = 0;
        do {
            int16_t *p = base;
            int c = 0;
            int cnt = 0x20;
            do {
                int hi = (c / 15) << 5;
                int b = 0;
                int cnt2 = 0x20;
                do {
                    int mid = (((b / 15) + hi) << 5);
                    e = 0;
                    for (m = 0; m < 0x20; m++) {
                        int16_t v = (int16_t)(e / 15 + mid);
                        p[-0x8000] = v;
                        *p = v;
                        p++;
                        e += j;
                    }
                    b += j;
                    cnt2--;
                } while (cnt2 != 0);
                c += j;
                cnt--;
            } while (cnt != 0);
            base += 0x10000;
            j++;
        } while ((int32_t)(uintptr_t)base < ADDR(Input_ImeState));
    }
}
