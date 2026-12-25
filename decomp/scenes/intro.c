/* Intro pictures before the title screen */
#include "../types/asset_list.h"
#include "../types/game.h"
#include "../types/keys.h"
#include "../types/screen.h"

/* resets a title-screen state object and loads title/title.txt */
GAME_FN(0x4885a0, THISCALL, uint32_t, IntroScreen_Init, (IntroScreen *self)) {
    CALL(KeyBindings_IgnoreUntilUpdate, (uint8_t *)self->screen.game + 0x410);
    uint8_t *obj = (uint8_t *)self->screen.game + 0x248;
    VCALL(obj, 0x18);
    self->time = -4;
    self->step = 0;
    CALL(ImageList_LoadGameFile, &self->pictures, STR(0x5ec7d4, "title/title.txt"));
    return CALL(Audio_FadeOutMusic, 0x10);
}

/* the slots of the original frame the drawing part uses */
typedef struct IntroFrame {
    uint8_t unused[0xc];
    int32_t slot;           /* of the step's picture */
    uint8_t flicker;        /* passed on as 32 bits, the other three bytes are left as they were */
} IntroFrame;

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
        brightness = magic_div15((0x1e0 - time) / 4 / 2 * 255);
        *(uint8_t *)(frame + 0x10) = time / 4 % 2 == 0;
    } else {
#define self ((IntroScreen *)self)
        VCALL(&self->pictures, ASSETLIST_UNLOAD, IntroScreen_StepIds[self->step]);
        uint32_t next = self->step + 1;
        self->time = 0;
        self->step = next;

        uint32_t result = VCALL(param, SURFACE_FILL_RECT, 0);
        if (self->step == 3)
            result = VCALL(self->screen.scenes, 0, SCREEN_TITLE);
        return result;
#undef self
    }

#define self ((IntroScreen *)self)
    IntroFrame *frame2 = (IntroFrame *)frame;
#define frame frame2
    Layout *pictures = &self->pictures;
    void *mapper = pictures->list.ref.obj;
    frame->slot = IntroScreen_StepIds[self->step];
    VCALL(mapper, 0, &frame->slot);
    VCALL(pictures, 8, frame->slot, 0xffffffff);
    uint32_t *ages = FIELD(uint32_t *, pictures, 0x28);
    uint32_t flags = FIELD(uint32_t, frame, 0x10);
    ages[frame->slot] = 0;
    void *image = ((OwnedPtr *)pictures->list.images.first)[frame->slot].ptr;
    Stage *transition = &((Game *)self->screen.game)->stage;
    return CALL(Transition_DrawProgress, param, transition, image, brightness, flags);
}
