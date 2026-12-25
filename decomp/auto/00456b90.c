#include "../decomp.h"

static uint32_t Load32(uint32_t addr) {
    return *(uint32_t *)(uintptr_t)addr;
}

static void Store32(uint32_t addr, uint32_t value) {
    *(uint32_t *)(uintptr_t)addr = value;
}

static int32_t Mul32(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a * (uint32_t)b);
}

/* updates an effect object's coordinates and issues its rendered pieces */
GAME_FN(0x456b90, THISCALL, void, DiceEffect_Draw, (uint8_t *self, uint32_t arg)) {
    uint32_t self_addr = (uint32_t)(uintptr_t)self;
    uint32_t *F = (uint32_t *)(void *)guest_frame();
    int32_t progress;
    int32_t y_below_300;
    int32_t sine;
    int32_t scale;
    int32_t current;
    int32_t vertical_tilt;

    (void)arg;

    progress = (int32_t)Load32(self_addr + 0x10);
    y_below_300 = ((int32_t)Load32(self_addr + 0x1c) < 300) ? 1 : 0;
    F[0x20 / 4] = (uint32_t)y_below_300;

    sine = 0;
    F[0x10 / 4] = 0;

    if (progress < 0) {
        F[0x10 / 4] = 0;
        sine = 0;
    } else if (progress < 0x100) {
        uint32_t idx = (((uint32_t)progress & 0xffu) - 0x80u) & 0x1ffu;
        sine = Math_Cosines[idx] >> 7;
        F[0x10 / 4] = (uint32_t)sine;
    } else if (progress < 0x180) {
        uint32_t idx = ((((uint32_t)progress * 2u) & 0xffu) - 0x80u) & 0x1ffu;
        sine = Math_Cosines[idx] >> 9;
        F[0x10 / 4] = (uint32_t)sine;
    }

    scale = sine / 2 + 0x100;
    if (progress < -0xc0) {
        scale = (int32_t)((uint32_t)Mul32(progress, 4) + 0x400u);
    }

    if (progress > 0) {
        if (progress <= 0x180) {
            int32_t target_x = GAME_VAR(int32_t, 0x5db570);
            int32_t target_y = 0x16c + (y_below_300 ? -128 : 0);
            int32_t step = (0x180 - progress) / 8;
            int32_t old_x = (int32_t)Load32(self_addr + 0x18);
            int32_t old_y = (int32_t)Load32(self_addr + 0x1c);
            int32_t divisor = step + 1;

            F[0x34 / 4] = 300;
            F[0x30 / 4] = (uint32_t)target_x;

            Store32(self_addr + 0x18,
                    (uint32_t)(Mul32(old_x - target_x, step) / divisor + target_x));
            Store32(self_addr + 0x1c,
                    (uint32_t)(Mul32(old_y - target_y, step) / divisor + target_y));
        } else if (progress <= 0x1c0) {
            int32_t target_x = GAME_VAR(int32_t, 0x5db570);
            Store32(self_addr + 0x18, (uint32_t)target_x);
            if (y_below_300 != 0) {
                Store32(self_addr + 0x1c, (uint32_t)(progress - 0x94));
            } else {
                Store32(self_addr + 0x1c, (uint32_t)(0x2ec - progress));
            }
        }
    }

    current = (int32_t)Load32(self_addr + 0x10);

    if (current < 0x1c0) {
        int32_t face_index;
        int32_t face;
        int32_t base_angle;
        int32_t next_face;
        int32_t top_width;
        int32_t top_crop;
        int32_t crop_angle;
        int32_t top_row_height;
        uint32_t slot_index;
        uint32_t alloc_obj;
        uint32_t alloc_vt;
        uint32_t piece_manager;
        uint32_t manager_vt;
        uint32_t free_slots;
        uint32_t sprite_table;
        uint32_t sprite;
        uint32_t sprite_vt;
        int32_t lean;
        int32_t tilt_x;
        int32_t fit;
        int32_t renderer_addr;
        int32_t x;
        int32_t y;
        int32_t bottom_width;
        int32_t bottom_crop_angle;
        int32_t bottom_crop;
        int32_t bottom_row_height;
        int32_t drop;

        F[0x48 / 4] = 2;
        F[0x4c / 4] = 2;
        F[0x50 / 4] = 2;
        F[0x58 / 4] = 8;
        F[0x60 / 4] = 8;
        F[0x40 / 4] = 4;
        F[0x44 / 4] = 4;
        F[0x54 / 4] = 4;
        F[0x5c / 4] = 4;
        F[0x64 / 4] = 0;
        F[0x68 / 4] = 4;
        F[0x6c / 4] = 0;

        face_index = (int32_t)Load32(self_addr + 0x14);
        face = 0;
        if (current > 0x100) {
            if (face_index == 0) {
                face = (int32_t)ORIG_STACK(uint32_t, 0x3c);
            } else {
                face = (int32_t)F[(0x3c / 4) + face_index];
            }
        }
        F[0x14 / 4] = (uint32_t)face;

        base_angle = (int32_t)F[(0x54 / 4) + face_index];
        F[0x24 / 4] = (uint32_t)base_angle;

        next_face = face + 1;
        top_width = (int32_t)Load32(Load32(self_addr + 0x28) +
                                    (uint32_t)next_face * 8u + 4u);
        F[0x2c / 4] = (uint32_t)top_width;

        if (y_below_300 != 0) {
            crop_angle = current / 8 + base_angle + 0x100;
        } else {
            crop_angle = base_angle - current / 8 + 0xff;
        }
        top_crop = crop_angle % top_width;
        F[0x18 / 4] = (uint32_t)next_face;

        alloc_obj = Load32(self_addr + 0x70);
        alloc_vt = Load32(alloc_obj);
        CALL_THIS(Load32(alloc_vt), (void *)(uintptr_t)alloc_obj,
                  (void *)(F + (0x18 / 4)));

        slot_index = F[0x18 / 4];
        piece_manager = self_addr + 0x20;
        manager_vt = Load32(piece_manager);
        CALL_THIS(Load32(manager_vt + 8), (void *)(uintptr_t)piece_manager,
                  slot_index, 0xffffffffu);

        free_slots = Load32(self_addr + 0x48);
        Store32(free_slots + slot_index * 4u, 0);

        sprite_table = Load32(self_addr + 0x80);
        sprite = Load32(sprite_table + slot_index * 8u + 4u);
        sprite_vt = Load32(sprite);
        CALL_THIS(Load32(sprite_vt + 0x38), (void *)(uintptr_t)sprite,
                  (void *)(F + (0x28 / 4)), (void *)(F + (0x1c / 4)));

        F[0x44 / 4] = 0;
        top_row_height = (int32_t)F[0x28 / 4] / (int32_t)F[0x2c / 4];
        F[0x4c / 4] = F[0x1c / 4];
        F[0x2c / 4] = (uint32_t)top_row_height;
        F[0x40 / 4] = (uint32_t)Mul32(top_row_height, top_crop);
        F[0x48 / 4] = (uint32_t)Mul32(top_crop + 1, top_row_height);

        lean = Mul32((int32_t)F[0x10 / 4], 25) / 256;
        tilt_x = Mul32(scale, 7) / 256 + lean;
        F[0x38 / 4] = (uint32_t)tilt_x;

        vertical_tilt = Mul32(scale, 9) / 256 + lean;

        fit = (scale < 0x100) ? scale : 0x100;
        F[0x30 / 4] = (uint32_t)(Mul32(fit, top_row_height) / 256);
        F[0x34 / 4] = (uint32_t)(Mul32(fit, (int32_t)F[0x1c / 4]) / 256);

        F[0x18 / 4] = (uint32_t)(face + 1);
        alloc_obj = Load32(self_addr + 0x70);
        alloc_vt = Load32(alloc_obj);
        CALL_THIS(Load32(alloc_vt), (void *)(uintptr_t)alloc_obj,
                  (void *)(F + (0x18 / 4)));

        slot_index = F[0x18 / 4];
        piece_manager = self_addr + 0x20;
        manager_vt = Load32(piece_manager);
        CALL_THIS(Load32(manager_vt + 8), (void *)(uintptr_t)piece_manager,
                  slot_index, 0xffffffffu);

        free_slots = Load32(self_addr + 0x48);
        Store32(free_slots + slot_index * 4u, 0);

        renderer_addr = (int32_t)F[0x74 / 4];
        F[0x2c / 4] = Load32((uint32_t)renderer_addr);

        y = vertical_tilt - (int32_t)F[0x34 / 4] / 2
            + (int32_t)Load32(self_addr + 0x1c);
        x = (int32_t)Load32(self_addr + 0x18)
            - (int32_t)F[0x30 / 4] / 2
            + (int32_t)F[0x38 / 4];

        sprite_table = Load32(self_addr + 0x80);
        sprite = Load32(sprite_table + slot_index * 8u + 4u);
        CALL_THIS(Load32((uint32_t)F[0x2c / 4] + 0x4c),
                  (void *)(uintptr_t)renderer_addr,
                  (void *)(uintptr_t)sprite,
                  x, y,
                  (void *)(F + (0x40 / 4)),
                  (void *)(F + (0x30 / 4)),
                  0u);

        face = (int32_t)F[0x14 / 4];
        bottom_width = (int32_t)Load32(Load32(self_addr + 0x28) +
                                       (uint32_t)face * 8u + 4u);
        F[0x28 / 4] = (uint32_t)bottom_width;

        if (y_below_300 != 0) {
            bottom_crop_angle = current / 8 + (int32_t)F[0x24 / 4] + 0x100;
        } else {
            bottom_crop_angle = (int32_t)F[0x24 / 4] - current / 8 + 0xff;
        }
        bottom_crop = bottom_crop_angle % bottom_width;
        F[0x18 / 4] = (uint32_t)face;

        alloc_obj = Load32(self_addr + 0x70);
        alloc_vt = Load32(alloc_obj);
        CALL_THIS(Load32(alloc_vt), (void *)(uintptr_t)alloc_obj,
                  (void *)(F + (0x18 / 4)));

        slot_index = F[0x18 / 4];
        piece_manager = self_addr + 0x20;
        manager_vt = Load32(piece_manager);
        CALL_THIS(Load32(manager_vt + 8), (void *)(uintptr_t)piece_manager,
                  slot_index, 0xffffffffu);

        free_slots = Load32(self_addr + 0x48);
        Store32(free_slots + slot_index * 4u, 0);

        sprite_table = Load32(self_addr + 0x80);
        sprite = Load32(sprite_table + slot_index * 8u + 4u);
        sprite_vt = Load32(sprite);
        CALL_THIS(Load32(sprite_vt + 0x38), (void *)(uintptr_t)sprite,
                  (void *)(F + (0x2c / 4)), (void *)(F + (0x24 / 4)));

        F[0x44 / 4] = 0;
        bottom_row_height = (int32_t)F[0x2c / 4] / (int32_t)F[0x28 / 4];
        F[0x4c / 4] = F[0x24 / 4];

        F[0x40 / 4] = (uint32_t)Mul32(bottom_row_height, bottom_crop);
        F[0x48 / 4] = (uint32_t)Mul32(bottom_crop + 1, bottom_row_height);

        drop = Mul32(-50, (int32_t)F[0x10 / 4]) / 256;

        F[0x30 / 4] = (uint32_t)(Mul32(bottom_row_height, scale) / 256);
        F[0x34 / 4] = (uint32_t)(Mul32((int32_t)F[0x24 / 4], scale) / 256);

        F[0x18 / 4] = (uint32_t)face;
        alloc_obj = Load32(self_addr + 0x70);
        alloc_vt = Load32(alloc_obj);
        CALL_THIS(Load32(alloc_vt), (void *)(uintptr_t)alloc_obj,
                  (void *)(F + (0x18 / 4)));

        slot_index = F[0x18 / 4];
        piece_manager = self_addr + 0x20;
        manager_vt = Load32(piece_manager);
        CALL_THIS(Load32(manager_vt + 8), (void *)(uintptr_t)piece_manager,
                  slot_index, 0xffffffffu);

        free_slots = Load32(self_addr + 0x48);
        Store32(free_slots + slot_index * 4u, 0);

        y = drop - (int32_t)F[0x30 / 4] / 2
            + (int32_t)Load32(self_addr + 0x1c);
        x = (int32_t)Load32(self_addr + 0x18)
            - (int32_t)F[0x30 / 4] / 2;

        sprite_table = Load32(self_addr + 0x80);
        sprite = Load32(sprite_table + slot_index * 8u + 4u);
        CALL_THIS(Load32(Load32((uint32_t)renderer_addr) + 0x4c),
                  (void *)(uintptr_t)renderer_addr,
                  (void *)(uintptr_t)sprite,
                  x, y,
                  (void *)(F + (0x40 / 4)),
                  (void *)(F + (0x30 / 4)),
                  0u);
    } else {
        int32_t renderer_addr;
        int32_t piece;
        uint32_t alloc_obj;
        uint32_t alloc_vt;
        uint32_t piece_manager;
        uint32_t manager_vt;
        uint32_t free_slots;
        uint32_t sprite_table;
        uint32_t sprite;
        uint32_t sprite_vt;
        uint32_t slot_index;
        int32_t half_size;
        int32_t x;
        int32_t y;

        F[0x14 / 4] = 0x100;
        if (current > 0x2c0) {
            F[0x14 / 4] = (uint32_t)Mul32(0x300 - current, 4);
        }

        piece = (int32_t)Load32(self_addr + 0x14) + 6;
        F[0x18 / 4] = (uint32_t)piece;

        alloc_obj = Load32(self_addr + 0x70);
        alloc_vt = Load32(alloc_obj);
        CALL_THIS(Load32(alloc_vt), (void *)(uintptr_t)alloc_obj,
                  (void *)(F + (0x18 / 4)));

        slot_index = F[0x18 / 4];
        piece_manager = self_addr + 0x20;
        manager_vt = Load32(piece_manager);
        CALL_THIS(Load32(manager_vt + 8), (void *)(uintptr_t)piece_manager,
                  slot_index, 0xffffffffu);

        free_slots = Load32(self_addr + 0x48);
        Store32(free_slots + slot_index * 4u, 0);

        sprite_table = Load32(self_addr + 0x80);
        sprite = Load32(sprite_table + slot_index * 8u + 4u);
        sprite_vt = Load32(sprite);
        CALL_THIS(Load32(sprite_vt + 0x38), (void *)(uintptr_t)sprite,
                  (void *)(F + (0x24 / 4)), (void *)(F + (0x2c / 4)));

        F[0x18 / 4] = 6;
        alloc_obj = Load32(self_addr + 0x70);
        alloc_vt = Load32(alloc_obj);
        CALL_THIS(Load32(alloc_vt), (void *)(uintptr_t)alloc_obj,
                  (void *)(F + (0x18 / 4)));

        slot_index = F[0x18 / 4];
        piece_manager = self_addr + 0x20;
        manager_vt = Load32(piece_manager);
        CALL_THIS(Load32(manager_vt + 8), (void *)(uintptr_t)piece_manager,
                  slot_index, 0xffffffffu);

        free_slots = Load32(self_addr + 0x48);
        Store32(free_slots + slot_index * 4u, 0);

        renderer_addr = (int32_t)F[0x74 / 4];
        half_size = (int32_t)F[0x24 / 4] / 2;
        x = (int32_t)Load32(self_addr + 0x18) - half_size;
        y = (int32_t)Load32(self_addr + 0x1c) - half_size;

        sprite_table = Load32(self_addr + 0x80);
        sprite = Load32(sprite_table + slot_index * 8u + 4u);
        CALL_THIS(Load32(Load32((uint32_t)renderer_addr) + 0x48),
                  (void *)(uintptr_t)renderer_addr,
                  (void *)(uintptr_t)sprite,
                  x, y,
                  (int32_t)F[0x14 / 4],
                  0u, 0u, 0u);

        F[0x74 / 4] = (uint32_t)piece;
        alloc_obj = Load32(self_addr + 0x70);
        alloc_vt = Load32(alloc_obj);
        CALL_THIS(Load32(alloc_vt), (void *)(uintptr_t)alloc_obj,
                  (void *)(F + (0x74 / 4)));

        slot_index = F[0x74 / 4];
        piece_manager = self_addr + 0x20;
        manager_vt = Load32(piece_manager);
        CALL_THIS(Load32(manager_vt + 8), (void *)(uintptr_t)piece_manager,
                  slot_index, 0xffffffffu);

        free_slots = Load32(self_addr + 0x48);
        Store32(free_slots + slot_index * 4u, 0);

        half_size = (int32_t)F[0x24 / 4] / 2;
        x = (int32_t)Load32(self_addr + 0x18) - half_size;
        y = (int32_t)Load32(self_addr + 0x1c) - half_size;

        sprite_table = Load32(self_addr + 0x80);
        sprite = Load32(sprite_table + slot_index * 8u + 4u);
        CALL_THIS(Load32(Load32((uint32_t)renderer_addr) + 0x48),
                  (void *)(uintptr_t)renderer_addr,
                  (void *)(uintptr_t)sprite,
                  x, y,
                  (int32_t)F[0x14 / 4],
                  0u, 0u, 0u);
    }

    current = (int32_t)Load32(self_addr + 0x10);
    if (current == 0x100 || current == 0x180) {
        CALL(Sound_Play, 0x1000001c, 0);
    }
}
