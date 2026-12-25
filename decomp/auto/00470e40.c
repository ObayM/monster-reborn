#include "../decomp.h"

/* Initializes UI state, formats an internal string, counts space-separated words, and returns adjusted length */
GAME_FN(0x470e40, THISCALL, int32_t, ListScreen_MeasureName, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t obj, r, str, vtbl, fn;
    uint32_t edx, eax, ecx, index, wordCount, result;
    uint8_t afterSpace;

    (void)a1; (void)a2; (void)a3; (void)a4;

    obj = *(uint32_t *)(self + 0xdd8u);
    r = CALL(Language_AdjustId, 0u);
    *(uint32_t *)(obj + 0x1cu) = r;

    CALL(TextStyle_SetSize, *(uint32_t *)(self + 0xdd8u), 0xeu);

    obj = *(uint32_t *)(self + 0xdd8u);
    *(uint32_t *)(obj + 0x4u) = 0xe4u;
    CALL(Font_Construct, (uint32_t)(frame + 0x10));

    str = *(volatile uint32_t *)(frame + 0x70);
    if (str == 0) {
        str = ADDR(String_Empty);
    }

    obj = *(uint32_t *)(self + 0xdd8u);
    vtbl = *(uint32_t *)(self + 0xf84u);
    fn = *(uint32_t *)(vtbl + 0x24u);
    CALL_THIS(fn, self + 0xf84u, (uint32_t)(frame + 0x10), obj, str);

    CALL(Font_Measure, (uint32_t)(frame + 0x10), (uint32_t)(frame + 0x08), (uint32_t)(frame + 0x0c));

    edx = *(volatile uint32_t *)(frame + 0x74);
    wordCount = 0;
    afterSpace = 0;
    index = 0;

    if ((int32_t)edx > 0) {
        eax = *(volatile uint32_t *)(frame + 0x70);
        do {
            uint32_t ch;

            if (afterSpace != 0) {
                if ((uint32_t)edx < index || eax == 0) {
                    ecx = ADDR(String_Empty);
                } else {
                    uint8_t ref = *(uint8_t *)(eax - 1u);
                    if (ref != 0 && ref != 0xffu) {
                        CALL(String_Reserve, (uint32_t)(frame + 0x6c), edx, 0u);
                        edx = *(volatile uint32_t *)(frame + 0x74);
                        eax = *(volatile uint32_t *)(frame + 0x70);
                    }
                    if (eax != 0) {
                        *(volatile uint8_t *)(eax - 1u) = 0xffu;
                        edx = *(volatile uint32_t *)(frame + 0x74);
                        eax = *(volatile uint32_t *)(frame + 0x70);
                    }
                    ecx = eax + index;
                }
                ch = *(uint8_t *)ecx;
                if (ch != 0x20u) {
                    wordCount++;
                    afterSpace = 0;
                }
            } else {
                if ((uint32_t)edx < index || eax == 0) {
                    ecx = ADDR(String_Empty);
                } else {
                    uint8_t ref = *(uint8_t *)(eax - 1u);
                    if (ref != 0 && ref != 0xffu) {
                        CALL(String_Reserve, (uint32_t)(frame + 0x6c), edx, 0u);
                        edx = *(volatile uint32_t *)(frame + 0x74);
                        eax = *(volatile uint32_t *)(frame + 0x70);
                    }
                    if (eax != 0) {
                        *(volatile uint8_t *)(eax - 1u) = 0xffu;
                        edx = *(volatile uint32_t *)(frame + 0x74);
                        eax = *(volatile uint32_t *)(frame + 0x70);
                    }
                    ecx = eax + index;
                }
                ch = *(uint8_t *)ecx;
                if (ch == 0x20u) {
                    afterSpace = 1;
                }
            }

            index++;
        } while ((int32_t)index < (int32_t)edx);
    }

    result = *(volatile uint32_t *)(frame + 0x08);
    result = result - wordCount;
    result = result - 1u;

    CALL(Font_Destruct, (uint32_t)(frame + 0x10));

    ecx = *(volatile uint32_t *)(frame + 0x70);
    if (ecx != 0) {
        uint8_t ref = *(volatile uint8_t *)(ecx - 1u);
        if (ref == 0 || ref == 0xffu) {
            ecx = ecx - 1u;
            CALL(Mem_Free, ecx);
        } else {
            *(volatile uint8_t *)(ecx - 1u) = (uint8_t)(ref - 1u);
        }
    }

    return (int32_t)result;
}
