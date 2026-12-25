#include "../decomp.h"

static uint32_t read32(uint32_t address)
{
    return *(volatile uint32_t *)(uintptr_t)address;
}

static void write32(uint32_t address, uint32_t value)
{
    *(volatile uint32_t *)(uintptr_t)address = value;
}

static int32_t sar32(int32_t value, unsigned count)
{
    uint32_t bits = (uint32_t)value;
    if (count == 0) return value;
    uint32_t result = bits >> count;
    if (value < 0) result |= 0xffffffffu << (32u - count);
    return (int32_t)result;
}

/* draws the new terrain picture in the last part of the fade, using scratch space in the caller's frame */
GAME_FN(0x449120, THISCALL, void, TerrainFade_Draw, (uint8_t *self, uint8_t *renderer)) {
    uint32_t self_addr = (uint32_t)(uintptr_t)self;
    uint32_t frame = (uint32_t)(uintptr_t)guest_frame();
    int32_t time = (int32_t)read32(self_addr + 0x10);

    if (time < 0x40) return;
    if (time < 0x180) return;
    if (time >= 0x280) return;

    uint32_t terrain = read32(self_addr + 0x14);
    if (terrain == 0) {
        write32(self_addr + 0x10, 0x280);
        return;
    }

    time -= 0x180;
    if (time >= 0x40) {
        if (time <= 0xc0) time = 0x40;
        else time -= 0x80;
    }

    uint32_t pictures = read32(self_addr + 0x18);
    uint32_t image_id = terrain + terrain + 1u;
    write32(frame + 0x10, image_id);

    uint32_t controller = read32(pictures + 0x50);
    uint32_t method = read32(read32(controller));
    CALL_THIS(method, (void *)(uintptr_t)controller, (void *)(uintptr_t)(frame + 0x10));

    image_id = read32(frame + 0x10);
    method = read32(read32(pictures) + 8u);
    CALL_THIS(method, (void *)(uintptr_t)pictures, image_id, 0xffffffffu);

    uint32_t slots = read32(pictures + 0x28);
    image_id = read32(frame + 0x10);
    write32(slots + image_id * 4u, 0);

    uint32_t image_list = read32(pictures + 0x60);
    uint32_t image = read32(image_list + image_id * 8u + 4u);
    method = read32(read32(image) + 0x38u);
    CALL_THIS(method, (void *)(uintptr_t)image,
              (void *)(uintptr_t)(frame + 0x18),
              (void *)(uintptr_t)(frame + 0x14));

    uint32_t base_y = GAME_VAR(uint32_t, 0x5db570);

    uint32_t angle = (uint32_t)time * 2u;
    uint32_t cosine_index_a = angle & 0x1ffu;
    uint32_t cosine_index_b = (angle - 0x80u) & 0x1ffu;

    uint32_t cosine_a = read32(ADDR(Math_Cosines) + cosine_index_a * 4u);
    uint32_t scaled_cosine = (0u - cosine_a) << 6;
    int32_t height_offset = sar32((int32_t)scaled_cosine, 16u);
    int32_t height_scale = (int32_t)((uint32_t)height_offset + 0x80u);
    uint32_t height_product = (uint32_t)height_scale * read32(frame + 0x18);
    int32_t height = (int32_t)height_product / 128;
    write32(frame + 0x1c, (uint32_t)height);

    int32_t cosine_b = (int32_t)read32(ADDR(Math_Cosines) + cosine_index_b * 4u);
    uint32_t width_product = (uint32_t)cosine_b * read32(frame + 0x14);
    int32_t alpha = sar32(cosine_b, 8u);
    int32_t width = sar32((int32_t)width_product, 16u);
    write32(frame + 0x20, (uint32_t)width);

    if (alpha >= 0x100) {
        uint32_t current_terrain = read32(self_addr + 0x14);
        uint32_t current_pictures = read32(self_addr + 0x18);
        uint32_t current_controller = read32(current_pictures + 0x50);
        uint32_t current_id = current_terrain + current_terrain + 1u;
        write32(frame + 0x10, current_id);

        method = read32(read32(current_controller));
        CALL_THIS(method, (void *)(uintptr_t)current_controller,
                  (void *)(uintptr_t)(frame + 0x10));

        current_id = read32(frame + 0x10);
        method = read32(read32(current_pictures) + 8u);
        CALL_THIS(method, (void *)(uintptr_t)current_pictures, current_id, 0xffffffffu);

        uint32_t current_slots = read32(current_pictures + 0x28);
        current_id = read32(frame + 0x10);
        write32(current_slots + current_id * 4u, 0);

        int32_t picture_width = (int32_t)read32(frame + 0x14);
        uint32_t x = 0x12cu - (uint32_t)(picture_width / 2);
        int32_t picture_height = (int32_t)read32(frame + 0x18);
        uint32_t y = base_y - (uint32_t)(picture_height / 2);

        uint32_t current_list = read32(current_pictures + 0x60);
        current_id = read32(frame + 0x10);
        uint32_t current_image = read32(current_list + current_id * 8u + 4u);

        uint32_t renderer_addr = (uint32_t)(uintptr_t)renderer;
        uint32_t draw = read32(read32(renderer_addr) + 0x4cu);
        CALL_THIS(draw, renderer, current_image, y, x, 0u, 0u, 0u);
        return;
    }

    if (alpha == 0) return;

    {
        uint32_t current_terrain = read32(self_addr + 0x14);
        uint32_t current_pictures = read32(self_addr + 0x18);
        uint32_t current_controller = read32(current_pictures + 0x50);
        uint32_t current_id = current_terrain + current_terrain + 1u;
        write32(frame + 0x10, current_id);

        method = read32(read32(current_controller));
        CALL_THIS(method, (void *)(uintptr_t)current_controller,
                  (void *)(uintptr_t)(frame + 0x10));

        current_id = read32(frame + 0x10);
        method = read32(read32(current_pictures) + 8u);
        CALL_THIS(method, (void *)(uintptr_t)current_pictures, current_id, 0xffffffffu);

        uint32_t current_slots = read32(current_pictures + 0x28);
        current_id = read32(frame + 0x10);
        write32(current_slots + current_id * 4u, 0);

        int32_t scaled_width = (int32_t)read32(frame + 0x20);
        uint32_t x = 0x12cu - (uint32_t)(scaled_width / 2);
        int32_t scaled_height = (int32_t)read32(frame + 0x1c);
        uint32_t y = base_y - (uint32_t)(scaled_height / 2);

        uint32_t current_list = read32(current_pictures + 0x60);
        current_id = read32(frame + 0x10);
        uint32_t current_image = read32(current_list + current_id * 8u + 4u);

        uint32_t renderer_addr = (uint32_t)(uintptr_t)renderer;
        uint32_t draw = read32(read32(renderer_addr) + 0x18u);
        CALL_THIS(draw, renderer, current_image, y, x, (uint32_t)alpha, 0u,
                  (void *)(uintptr_t)(frame + 0x1c), 0u);
    }
}
