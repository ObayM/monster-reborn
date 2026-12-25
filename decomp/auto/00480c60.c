#include "../types/duel.h"
#include "../pictures.h"

static int32_t Sar32(int32_t value, unsigned shift) {
    uint32_t bits = (uint32_t)value;
    if (shift == 0) return value;
    if (value < 0) return (int32_t)((bits >> shift) | (~0u << (32 - shift)));
    return (int32_t)(bits >> shift);
}

/* positions a stage sprite and draws it through one of the game's sprite/device objects */
GAME_FN(0x480c60, THISCALL, void, PhaseName_Draw, (uint8_t *self, uint8_t *arg)) {
    uint8_t *device = arg;
    uint32_t picked = 0;
    int32_t width = 0;
    int32_t height = 0;

    int32_t phase = (int32_t)FIELD(uint32_t, self, 0xa0);
    if (phase == -1) return;

    uint32_t opponent = (~(uint32_t)Duel_Seats) & 1u;
    uint32_t for_opponent = (FIELD(uint32_t, self, 0x9c) == opponent) ? 1u : 0u;

    if (phase >= 6) {
        int32_t time = (int32_t)FIELD(uint32_t, self, 0xa4);
        int32_t start = 0x24 - (int32_t)for_opponent * 10;
        int32_t entry = start;
        uint32_t angle = 0;

        if (time < 0x40) {
            angle = (0x40u - (uint32_t)time) * 2u;
        } else if (time > 0x140) {
            if (time >= 0x180) {
                uint8_t *vt = (uint8_t *)FIELD(uint32_t, self + 0x10, 0);
                FIELD(uint32_t, self, 0xa0) = 0xffffffffu;
                CALL_THIS(FIELD(uint32_t, vt, 0x14), self + 0x10, 0x7fffffffu);
                return;
            }
            angle = (0x140u - (uint32_t)time) * 2u;
            entry = start + 9;
        } else {
            int32_t step = (time - 0x40) / 16;
            if (step >= 8) step = 8;
            entry = start + step + 1;
            angle = 0;
        }

        if (entry > start) {
            uint8_t *vt = (uint8_t *)FIELD(uint32_t, self + 0x10, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0xc), self + 0x10, (uint32_t)(entry - 1));
        }

        int32_t center = GAME_VAR(int32_t, 0x5db570);
        picked = (uint32_t)entry;

        {
            uint8_t *manager = (uint8_t *)FIELD(uint32_t, self, 0x60);
            uint8_t *manager_vtable = (uint8_t *)FIELD(uint32_t, manager, 0);
            CALL_THIS(FIELD(uint32_t, manager_vtable, 0), manager, (uint32_t)&picked);
        }

        uint32_t index = picked;
        {
            uint8_t *pictures = self + 0x10;
            uint8_t *vt = (uint8_t *)FIELD(uint32_t, pictures, 0);
            CALL_THIS(FIELD(uint32_t, vt, 8), pictures, index, 0xffffffffu);

            uint32_t *shown = (uint32_t *)FIELD(uint32_t, self, 0x38);
            shown[index] = 0;

            uint8_t *images = (uint8_t *)FIELD(uint32_t, self, 0x70);
            uint8_t *picture = (uint8_t *)FIELD(uint32_t, images, index * 8u + 4u);
            CALL(Sprite_DrawSkewed, (uint32_t)device, (uint32_t)picture, (uint32_t)center, 300u, angle);
        }
        return;
    }

    int32_t time = (int32_t)FIELD(uint32_t, self, 0xa4);
    uint8_t *pictures = self + 0x10;
    uint8_t *picture;

    picked = (uint32_t)phase + for_opponent * 6u;
    {
        uint8_t *manager = (uint8_t *)FIELD(uint32_t, self, 0x60);
        uint8_t *manager_vtable = (uint8_t *)FIELD(uint32_t, manager, 0);
        CALL_THIS(FIELD(uint32_t, manager_vtable, 0), manager, (uint32_t)&picked);
    }

    uint32_t index = picked;
    {
        uint8_t *vt = (uint8_t *)FIELD(uint32_t, pictures, 0);
        CALL_THIS(FIELD(uint32_t, vt, 8), pictures, index, 0xffffffffu);

        uint32_t *shown = (uint32_t *)FIELD(uint32_t, self, 0x38);
        shown[index] = 0;

        uint8_t *images = (uint8_t *)FIELD(uint32_t, self, 0x70);
        picture = (uint8_t *)FIELD(uint32_t, images, index * 8u + 4u);

        uint8_t *picture_vtable = (uint8_t *)FIELD(uint32_t, picture, 0);
        CALL_THIS(FIELD(uint32_t, picture_vtable, 0x38), picture, (uint32_t)&width, (uint32_t)&height);
    }

    int32_t center = GAME_VAR(int32_t, 0x5db570);

    if (time < 0x40) {
        uint32_t table_index = ((uint32_t)time * 2u) & 0x1ffu;
        int32_t table_value = ((const int32_t *)0xa52ee8)[table_index];
        int32_t spread = Sar32(table_value, 10);
        uint32_t angle = (uint32_t)time * 3u;
        uint32_t y = 300u - (uint32_t)(height / 2);
        uint32_t left = ((uint32_t)center - (uint32_t)(width / 2)) - (uint32_t)spread;
        uint32_t right = ((uint32_t)center - (uint32_t)(width / 2)) + (uint32_t)spread;

        {
            uint8_t *vt = (uint8_t *)FIELD(uint32_t, device, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0x10), device, (uint32_t)picture, left, y, angle, 0, 0, 0);
        }
        {
            uint8_t *vt = (uint8_t *)FIELD(uint32_t, device, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0x10), device, (uint32_t)picture, right, y, angle, 0, 0, 0);
        }
        return;
    }

    if (time > 0x80) {
        if (time < 0x100) {
            uint32_t table_index = ((uint32_t)time - 0x80u) & 0x1ffu;
            int32_t table_value = ((const int32_t *)0xa52ee8)[table_index];
            int32_t spread = Sar32(table_value, 8);
            uint32_t y = 300u - (uint32_t)(height / 2);
            uint32_t x = (uint32_t)center - (uint32_t)(width / 2);
            uint8_t *vt = (uint8_t *)FIELD(uint32_t, device, 0);
            CALL_THIS(FIELD(uint32_t, vt, 0x10), device, (uint32_t)picture, x, y, (uint32_t)spread, 0, 0, 0);
            return;
        }

        uint8_t *vt = (uint8_t *)FIELD(uint32_t, pictures, 0);
        FIELD(uint32_t, self, 0xa0) = 0xffffffffu;
        CALL_THIS(FIELD(uint32_t, vt, 0x14), pictures, 0x7fffffffu);
        return;
    }

    int32_t step = (time - 0x40) / 8;
    if (phase == PHASE_BATTLE && step < 7) {
        picked = for_opponent * 7u + (uint32_t)step + 0xcu;
        {
            uint8_t *manager = (uint8_t *)FIELD(uint32_t, self, 0x60);
            uint8_t *manager_vtable = (uint8_t *)FIELD(uint32_t, manager, 0);
            CALL_THIS(FIELD(uint32_t, manager_vtable, 0), manager, (uint32_t)&picked);
        }

        uint32_t glow_index = picked;
        {
            uint8_t *vt = (uint8_t *)FIELD(uint32_t, pictures, 0);
            CALL_THIS(FIELD(uint32_t, vt, 8), pictures, glow_index, 0xffffffffu);

            uint32_t *shown = (uint32_t *)FIELD(uint32_t, self, 0x38);
            shown[glow_index] = 0;

            uint8_t *images = (uint8_t *)FIELD(uint32_t, self, 0x70);
            uint8_t *glow_picture = (uint8_t *)FIELD(uint32_t, images, glow_index * 8u + 4u);

            uint32_t y = 300u - (uint32_t)(height / 2);
            uint32_t x = (uint32_t)center - (uint32_t)(width / 2);
            uint8_t *vt2 = (uint8_t *)FIELD(uint32_t, device, 0);
            CALL_THIS(FIELD(uint32_t, vt2, 8), device, (uint32_t)glow_picture, x, y, 0, 0, 0);
        }
        return;
    }

    uint32_t y = 300u - (uint32_t)(height / 2);
    uint32_t x = (uint32_t)center - (uint32_t)(width / 2);
    uint32_t drawn;

    {
        uint8_t *vt = (uint8_t *)FIELD(uint32_t, device, 0);
        drawn = CALL_THIS(FIELD(uint32_t, vt, 8), device, (uint32_t)picture, x, y, 0, 0, 0);
    }

    int16_t fade = (int16_t)((int8_t)(uint8_t)(uint32_t)time * (int8_t)0xfe);
    uint32_t fade_arg = (drawn & 0xffff0000u) | (uint16_t)fade;

    /* the original reads the vtable back through its own frame here, so do the same */
    uint32_t vtable_arg = FIELD(uint32_t, device, 0);
    *(uint32_t *)((uint8_t *)guest_frame() + 0x30) = vtable_arg;
    uint32_t vtable_loaded = *(uint32_t *)((uint8_t *)guest_frame() + 0x30);

    CALL_THIS(FIELD(uint32_t, (uint8_t *)vtable_loaded, 0xb0), device, (uint32_t)picture, x, y, fade_arg, 0, 0, 0);
}
