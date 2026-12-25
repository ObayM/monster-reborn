#include "../decomp.h"

/* Measures the typed file name with the list's text style, one pixel less for every word in it */
GAME_FN(0x470e40, THISCALL, int32_t, ListScreen_MeasureName, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    (void)a1; (void)a2; (void)a3; (void)a4;

    uint32_t style = *(uint32_t *)(self + 0xdd8u);
    uint32_t adjusted = CALL(Language_AdjustId, 0u);
    *(uint32_t *)(style + 0x1cu) = adjusted;

    CALL(TextStyle_SetSize, *(uint32_t *)(self + 0xdd8u), 0xeu);

    style = *(uint32_t *)(self + 0xdd8u);
    *(uint32_t *)(style + 0x4u) = 0xe4u;
    CALL(Font_Construct, (uint32_t)(frame + 0x10));

    uint32_t text = *(volatile uint32_t *)(frame + 0x70);
    if (text == 0) {
        text = ADDR(String_Empty);
    }

    style = *(uint32_t *)(self + 0xdd8u);
    uint32_t vtable = *(uint32_t *)(self + 0xf84u);
    uint32_t get_text = *(uint32_t *)(vtable + 0x24u);
    CALL_THIS(get_text, self + 0xf84u, (uint32_t)(frame + 0x10), style, text);

    CALL(Font_Measure, (uint32_t)(frame + 0x10), (uint32_t)(frame + 0x08), (uint32_t)(frame + 0x0c));

    uint32_t length = *(volatile uint32_t *)(frame + 0x74);
    uint32_t words = 0;
    uint8_t after_space = 0;
    uint32_t i = 0;

    if ((int32_t)length > 0) {
        uint32_t chars = *(volatile uint32_t *)(frame + 0x70);
        do {
            uint32_t at;

            /* text[i], the way std::string does it: make the text unshared before looking at it */
            if (after_space != 0) {
                if ((uint32_t)length < i || chars == 0) {
                    at = ADDR(String_Empty);
                } else {
                    uint8_t users = *(uint8_t *)(chars - 1u);
                    if (users != 0 && users != 0xffu) {
                        CALL(String_Reserve, (uint32_t)(frame + 0x6c), length, 0u);
                        length = *(volatile uint32_t *)(frame + 0x74);
                        chars = *(volatile uint32_t *)(frame + 0x70);
                    }
                    if (chars != 0) {
                        *(volatile uint8_t *)(chars - 1u) = 0xffu;
                        length = *(volatile uint32_t *)(frame + 0x74);
                        chars = *(volatile uint32_t *)(frame + 0x70);
                    }
                    at = chars + i;
                }
                uint32_t ch = *(uint8_t *)at;
                if (ch != 0x20u) {
                    words++;
                    after_space = 0;
                }
            } else {
                if ((uint32_t)length < i || chars == 0) {
                    at = ADDR(String_Empty);
                } else {
                    uint8_t users = *(uint8_t *)(chars - 1u);
                    if (users != 0 && users != 0xffu) {
                        CALL(String_Reserve, (uint32_t)(frame + 0x6c), length, 0u);
                        length = *(volatile uint32_t *)(frame + 0x74);
                        chars = *(volatile uint32_t *)(frame + 0x70);
                    }
                    if (chars != 0) {
                        *(volatile uint8_t *)(chars - 1u) = 0xffu;
                        length = *(volatile uint32_t *)(frame + 0x74);
                        chars = *(volatile uint32_t *)(frame + 0x70);
                    }
                    at = chars + i;
                }
                uint32_t ch = *(uint8_t *)at;
                if (ch == 0x20u) {
                    after_space = 1;
                }
            }

            i++;
        } while ((int32_t)i < (int32_t)length);
    }

    uint32_t result = *(volatile uint32_t *)(frame + 0x08) - words - 1u;

    CALL(Font_Destruct, (uint32_t)(frame + 0x10));

    text = *(volatile uint32_t *)(frame + 0x70);
    if (text != 0) {
        uint8_t users = *(volatile uint8_t *)(text - 1u);
        if (users == 0 || users == 0xffu) {
            text = text - 1u;
            CALL(Mem_Free, text);
        } else {
            *(volatile uint8_t *)(text - 1u) = (uint8_t)(users - 1u);
        }
    }

    return (int32_t)result;
}
