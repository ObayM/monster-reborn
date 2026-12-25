#include "../types/keys.h"
#include "../pictures.h"

/* arithmetic shift right, the way the x86 does it */
static int32_t sar32(int32_t v, unsigned n) {
    n &= 31u;
    if (n == 0) return v;
    uint32_t r = (uint32_t)v >> n;
    if (v < 0) r |= ~((uint32_t)0xffffffffu >> n);
    return (int32_t)r;
}

/* signed division by 15, the way MSVC compiles it */
static int32_t magic_div15(int32_t x) {
    int64_t p = (int64_t)x * (int64_t)(int32_t)0x88888889;
    int32_t hi = (int32_t)((uint64_t)p >> 32);
    int32_t e = (int32_t)((uint32_t)hi + (uint32_t)x);
    int32_t q = sar32(e, 3);
    q = (int32_t)((uint32_t)q + ((uint32_t)q >> 31));
    return q;
}

/* steps the intro through its fades, lets the player skip ahead, and moves on when it ends */
GAME_FN(0x4885f0, THISCALL, uint32_t, IntroScreen_Update, (uint8_t *self, uint8_t *param)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t time = *(int32_t *)(self + 0x14) + 4;
    *(int32_t *)(self + 0x14) = time;

    uint32_t brightness;
    uint8_t faded;

    if (time <= 0x78) {
        int32_t quarter = time / 4;
        int32_t half = quarter / 2;
        uint32_t scaled = ((uint32_t)half << 8) - (uint32_t)half;
        brightness = (uint32_t)magic_div15((int32_t)scaled);

        uint32_t m = (uint32_t)quarter & 0x80000001u;
        if ((int32_t)m < 0) {
            m = (m - 1u) | 0xfffffffeu;
            m = m + 1u;
        }
        faded = (m == 1u) ? 1 : 0;
        *(uint8_t *)(frame + 0x10) = faded;
    } else if (time < 0x168) {
        brightness = 0x100;
        faded = 1;
        *(uint8_t *)(frame + 0x10) = faded;
        if (*(uint32_t *)(self + 0x10) != 0) {
            uint8_t *game = *(uint8_t **)(self + 0xc);
            uint8_t *movie_vtbl = *(uint8_t **)(game + 0x248);
            uint32_t state = CALL_THIS(*(uint32_t *)(movie_vtbl + 0x2c), game + 0x248);
            if ((state & 0xffu) != 0) {
                *(uint32_t *)(self + 0x14) = 0x164;
            } else {
                uint8_t *game2 = *(uint8_t **)(self + 0xc);
                uint32_t pressed = CALL(Keys_IsPressed, game2 + 0x410, KEY_CONFIRM);
                if ((pressed & 0xffu) != 0) {
                    *(uint32_t *)(self + 0x14) = 0x164;
                }
            }
        }
    } else if (time < 0x1e0) {
        int32_t remaining = 0x1e0 - time;
        int32_t quarter = remaining / 4;
        int32_t half = quarter / 2;
        uint32_t scaled = ((uint32_t)half << 8) - (uint32_t)half;
        brightness = (uint32_t)magic_div15((int32_t)scaled);

        int32_t fade_quarter = time / 4;
        uint32_t m = (uint32_t)fade_quarter & 0x80000001u;
        if ((int32_t)m < 0) {
            m = (m - 1u) | 0xfffffffeu;
            m = m + 1u;
        }
        faded = (m == 0u) ? 1 : 0;
        *(uint8_t *)(frame + 0x10) = faded;
    } else {
        int32_t step = *(int32_t *)(self + 0x10);
        uint8_t *layout_vtbl = *(uint8_t **)(self + 0x18);
        uint32_t entry = *(uint32_t *)(uintptr_t)(ADDR(IntroScreen_StepIds) + (uint32_t)step * 4u);
        CALL_THIS(*(uint32_t *)(layout_vtbl + 0xc), self + 0x18, entry);

        uint32_t next_step = *(uint32_t *)(self + 0x10) + 1u;
        *(uint32_t *)(self + 0x14) = 0;
        *(uint32_t *)(self + 0x10) = next_step;

        uint8_t *target_vtbl = *(uint8_t **)param;
        uint32_t result = CALL_THIS(*(uint32_t *)(target_vtbl + 0x44), param, 0);
        if (*(uint32_t *)(self + 0x10) == 3u) {
            uint8_t *scenes = *(uint8_t **)(self + 4);
            uint8_t *scenes_vtbl = *(uint8_t **)scenes;
            result = CALL_THIS(*(uint32_t *)scenes_vtbl, scenes, 2);
        }
        return result;
    }

    int32_t step = *(int32_t *)(self + 0x10);
    uint8_t *picture_list = *(uint8_t **)(self + 0x68);
    uint32_t entry = *(uint32_t *)(uintptr_t)(ADDR(IntroScreen_StepIds) + (uint32_t)step * 4u);
    *(uint32_t *)(frame + 0xc) = entry;

    uint8_t *list_vtbl = *(uint8_t **)picture_list;
    CALL_THIS(*(uint32_t *)list_vtbl, picture_list, frame + 0xc);

    uint32_t image = *(uint32_t *)(frame + 0xc);
    uint8_t *layout_vtbl = *(uint8_t **)(self + 0x18);
    CALL_THIS(*(uint32_t *)(layout_vtbl + 8), self + 0x18, image, 0xffffffffu);

    uint32_t age_array = (uint32_t)(uintptr_t)*(uint8_t **)(self + 0x40);
    uint32_t flags = *(uint32_t *)(frame + 0x10);
    image = *(uint32_t *)(frame + 0xc);
    *(uint32_t *)(uintptr_t)(age_array + image * 4u) = 0;

    uint32_t image_array = (uint32_t)(uintptr_t)*(uint8_t **)(self + 0x78);
    uint32_t image2 = *(uint32_t *)(frame + 0xc);
    uint32_t picture = *(uint32_t *)(uintptr_t)(image_array + image2 * 8u + 4u);
    uint8_t *transition = *(uint8_t **)(self + 0xc) + 0x38c;

    return CALL(Transition_DrawProgress, param, transition, picture, brightness, flags);
}
