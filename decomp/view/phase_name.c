/* Phase name banner */
#include "../types/asset_list.h"
#include "../types/duel.h"
#include "../types/phase_buttons.h"
#include "../types/surface.h"

GAME_EMPTY_INIT(0x480970, PhaseName_StaticInit)

/* lets go of a string's text: the byte in front counts who else uses it (Text_Release, written out here) */
static void ReleaseText(uint8_t *text) {
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
}

/* phase-name banner constructor: sets up the base and the layout, then passes "Mege/y/" +
 * "duel/phase_name/phase_name.txt" to the layout's vtable[0] */
GAME_FN(0x4809a0, THISCALL, uint32_t, PhaseName_Construct, (PhaseName *self)) {
    uint8_t allocator[2] = {0, 0};
    uint32_t file[4];           /* the String "duel/phase_name/phase_name.txt" */
    uint32_t folder[4];         /* the String "Mege/y/" */
    uint32_t full[4];           /* the two joined, handed to the layout */
    Layout *pictures = &self->pictures;
    uint32_t file_text, folder_text;

    CALL(ScreenObject_Construct, self, 1);
    CALL(AssetList_Construct, &pictures->list);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = ORIG_STACK(uint8_t, 0x12);
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->phase = -1;
    self->time = 0;
    self->base.vtbl = ADDR(PhaseName_Vtable);
    self->base.layer = 0x700;
    file_text = CALL(String_Construct, file, STR(0x5ec768, "duel/phase_name/phase_name.txt"), &allocator[0]);
    folder_text = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &allocator[1]);
    CALL(String_Concat, full, folder_text, file_text);
    VCALL(pictures, 0, full[0], full[1], full[2], full[3]);

    ReleaseText((uint8_t *)folder[1]);
    folder[1] = 0;
    folder[2] = 0;
    folder[3] = 0;
    ReleaseText((uint8_t *)file[1]);
    return (uint32_t)self;
}

/* whether a phase name is on screen */
GAME_FN(0x480b10, THISCALL, uint32_t, PhaseName_IsShown, (PhaseName *self)) {
    return self->phase != -1;
}

GAME_DELETE(0x480b20, PhaseName_Delete, DuelPhaseName_Destruct)

/* sets the phase the banner shows; for phase 3 it steps through three pictures and plays a sound */
GAME_FN(0x480b40, THISCALL, void, PhaseName_Show, (PhaseName *self, uint32_t player, int32_t phase)) {
    self->player = player;
    self->phase = phase;
    self->time = 0;
    if (phase == 3) {
        volatile uint32_t pad[2];
        pad[0] = 0;
        pad[1] = 0;
        Layout *pictures = &self->pictures;
        for (int32_t i = 1; i < 7; i += 2) {
            uint32_t other = ~Duel_Seats & 1;   /* the player not on this screen */
            uint32_t for_other = (player == other) ? 1 : 0;
            VCALL(pictures, ASSETLIST_USE, for_other * 7 + i + 0xc, 0xffffffff);
        }
        CALL(Sound_Play, 0x10000011, 0);
        pad[0] = 0;
        pad[1] = 0;
    }
}

/* shows the new-turn banner: records the player and runs the layout's animation for slots 1,3,5,7,9,
 * offset by 10 when the turn goes to the player not on this screen */
GAME_FN(0x480bc0, THISCALL, void, PhaseName_ShowTurn, (PhaseName *self, uint32_t player)) {
    self->player = player;
    self->phase = 6;
    self->time = 0;
    for (uint32_t index = 1; (int32_t)index < 10; index += 2) {
        Layout *pictures = &self->pictures;
        uint32_t variant = player == (SEATS.viewer ^ 1) ? 10 : 0;
        uint32_t vtable = FIELD(uint32_t, pictures, 0);
        CALL_THIS(vtable + 8 ? FIELD(uint32_t, vtable, SCREEN_OBJECT_UPDATE) : 0, pictures, index + variant + 0x1a, 0xffffffff);
    }
}

/* moves the banner's animation timer along, according to what it shows */
GAME_FN(0x480c20, THISCALL, uint32_t, PhaseName_Update, (PhaseName *self)) {
    int32_t phase = self->phase;
    if (phase == -1) return phase;
    if (phase != 3) {
        self->time += 8;
        return phase;
    }
    int32_t time = self->time;
    if (time >= 0x40 && time < 0x80) {
        self->time = time + 4;
        return time + 4;
    }
    self->time = time + 8;
    return time;
}

static int32_t Sar32(int32_t value, unsigned shift) {
    uint32_t bits = (uint32_t)value;
    if (shift == 0) return value;
    if (value < 0) return (int32_t)((bits >> shift) | (~0u << (32 - shift)));
    return (int32_t)(bits >> shift);
}

/* like picture(), but the slot is read only once after the lookup */
static uint32_t Banner_Picture(Layout *pictures, int *slot) {
    VCALL(pictures->list.ref.obj, 0, slot);
    int number = *slot;
    VCALL(pictures, 8, number, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[number] = 0;
    return (uint32_t)((OwnedPtr *)pictures->list.images.first)[number].ptr;
}

/* draws the banner with the phase's name, each kind with its own way in and out */
GAME_FN(0x480c60, THISCALL, void, PhaseName_Draw, (PhaseName *self, Surface *dest)) {
    Layout *pictures = &self->pictures;
    int slot = 0;
    int width = 0;
    int height = 0;

    int32_t phase = self->phase;
    if (phase == -1)
        return;

    uint32_t opponent = ~(uint32_t)Duel_Seats & 1;
    uint32_t for_opponent = (uint32_t)self->player == opponent;

    if (phase >= 6) {
        int32_t time = self->time;
        int32_t first = 0x24 - (int32_t)for_opponent * 10;
        int32_t number = first;
        uint32_t angle = 0;

        if (time < 0x40) {
            angle = (0x40u - (uint32_t)time) * 2;
        } else if (time > 0x140) {
            if (time >= 0x180) {
                uint32_t vtbl = pictures->list.vtbl;   /* read before phase is written */
                self->phase = -1;
                CALL_THIS(FIELD(uint32_t, vtbl, 0x14), pictures, 0x7fffffff);
                return;
            }
            angle = (0x140u - (uint32_t)time) * 2;
            number = first + 9;
        } else {
            int32_t step = (time - 0x40) / 16;
            if (step >= 8)
                step = 8;
            number = first + step + 1;
        }

        if (number > first)
            VCALL(pictures, ASSETLIST_UNLOAD, number - 1);

        int32_t center = GAME_VAR(int32_t, 0x5db570);
        slot = number;
        uint32_t banner = Banner_Picture(pictures, &slot);
        CALL(Sprite_DrawSkewed, dest, banner, center, 300, angle);
        return;
    }

    int32_t time = self->time;
    slot = phase + for_opponent * 6;
    uint32_t banner = Banner_Picture(pictures, &slot);
    VCALL(banner, SURFACE_GET_SIZE, &width, &height);

    int32_t center = GAME_VAR(int32_t, 0x5db570);

    if (time < 0x40) {
        int32_t spread = Sar32(Math_Cosines[(uint32_t)time * 2 & 0x1ff], 10);
        uint32_t scale = (uint32_t)time * 3;
        uint32_t y = 300u - (uint32_t)(height / 2);
        uint32_t left = (uint32_t)center - (uint32_t)(width / 2) - (uint32_t)spread;
        uint32_t right = (uint32_t)center - (uint32_t)(width / 2) + (uint32_t)spread;

        VCALL(dest, 0x10, banner, left, y, scale, 0, 0, 0);
        VCALL(dest, 0x10, banner, right, y, scale, 0, 0, 0);
        return;
    }

    if (time > 0x80) {
        if (time < 0x100) {
            int32_t scale = Sar32(Math_Cosines[((uint32_t)time - 0x80) & 0x1ff], 8);
            uint32_t y = 300u - (uint32_t)(height / 2);
            uint32_t x = (uint32_t)center - (uint32_t)(width / 2);
            VCALL(dest, 0x10, banner, x, y, scale, 0, 0, 0);
            return;
        }

        uint32_t vtbl = pictures->list.vtbl;
        self->phase = -1;
        CALL_THIS(FIELD(uint32_t, vtbl, 0x14), pictures, 0x7fffffff);
        return;
    }

    int32_t step = (time - 0x40) / 8;
    if (phase == PHASE_BATTLE && step < 7) {
        slot = for_opponent * 7 + step + 0xc;
        uint32_t glow = Banner_Picture(pictures, &slot);
        uint32_t y = 300u - (uint32_t)(height / 2);
        uint32_t x = (uint32_t)center - (uint32_t)(width / 2);
        VCALL(dest, SURFACE_COPY_KEYED, glow, x, y, 0, 0, 0);
        return;
    }

    uint32_t y = 300u - (uint32_t)(height / 2);
    uint32_t x = (uint32_t)center - (uint32_t)(width / 2);
    uint32_t drawn = VCALL(dest, SURFACE_COPY_KEYED, banner, x, y, 0, 0, 0);

    int16_t fade = (int16_t)((int8_t)(uint8_t)(uint32_t)time * (int8_t)0xfe);
    uint32_t alpha = (drawn & 0xffff0000u) | (uint16_t)fade;

    /* the original reads the vtable back through its own frame here, so do the same */
    FIELD(uint32_t, guest_frame(), 0x30) = dest->vtbl;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, guest_frame(), 0x30), 0xb0), dest, banner, x, y, alpha, 0, 0, 0);
}
