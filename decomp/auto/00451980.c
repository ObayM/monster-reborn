#include "../pictures.h"

/* draws the duel start sprite effect: makes the stage's third layer picture on first use, then draws the
 * effect's current picture scaled towards the screen centre, and clears the effect's flag at level 0x140 */

static uint32_t read_u32(uint32_t address) { return *(uint32_t *)(uintptr_t)address; }
static void write_u32(uint32_t address, uint32_t value) { *(uint32_t *)(uintptr_t)address = value; }
static void write_u8(uint32_t address, uint8_t value) { *(uint8_t *)(uintptr_t)address = value; }

/* signed division by 256 as emitted by MSVC (cdq; and edx,0xff; add; sar 8) */
static int32_t signed_div256(int32_t x)
{
    return (int32_t)((uint32_t)x + ((uint32_t)(x >> 31) & 0xffu)) >> 8;
}

/* signed division by 2 as emitted by MSVC (cdq; sub; sar 1) */
static int32_t signed_div2(int32_t x)
{
    return (int32_t)((uint32_t)x - (uint32_t)(x >> 31)) >> 1;
}

GAME_FN(0x451980, THISCALL, void, DuelStartEffect_Draw, (uint32_t self, uint32_t arg))
{
    /* slots of the original's own stack frame, used to keep values alive across the calls below */
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t game = (uint32_t)Game_Instance;
    uint32_t stage = game + 0x38c;

    uint32_t layer_object = read_u32(stage + 0x28);
    write_u32((uint32_t)(uintptr_t)(frame + 0x18), self);

    if (layer_object == 0) {
        uint32_t surface = CALL(Surface_MakeNew);
        uint32_t layer_vtable = read_u32(stage + 0x24);
        CALL_THIS(read_u32(layer_vtable + 4), stage + 0x24);
        if (surface != 0) {
            write_u32(stage + 0x28, surface);
            write_u32(stage + 0x30, stage + 0x24);
            write_u32(stage + 0x2c, stage + 0x24);
        }
        uint32_t object = read_u32(stage + 0x28);
        CALL_THIS(read_u32(read_u32(object) + 0x68), object, 0x320, 0x258, 0);
        object = read_u32(stage + 0x28);
        write_u8(object + 0x7a, 1);
    }

    {
        uint32_t object = read_u32(stage + 0x28);
        CALL_THIS(read_u32(read_u32(arg) + 0x0c), arg, object, 0, 0, 0, 0, 0);
    }

    int32_t level = (int32_t)read_u32(self + 0x10);
    int32_t scale;
    int32_t draw_scale;

    if (level < 0x40) {
        uint32_t index = ((uint32_t)level * 2u) & 0x1ffu;
        int32_t cosine = (int32_t)read_u32(ADDR(Math_Cosines) + index * 4u);
        int32_t quarter = signed_div256(cosine);
        quarter = signed_div2(quarter);
        scale = (int32_t)((uint32_t)quarter + 0x100u);
    } else {
        scale = 0x100;
    }

    if (level < 0x40) {
        uint32_t index = ((uint32_t)level * 2u - 0x80u) & 0x1ffu;
        draw_scale = (int32_t)read_u32(ADDR(Math_Cosines) + index * 4u) >> 8;
    } else if (level <= 0x100) {
        draw_scale = 0x100;
    } else {
        uint32_t index = ((uint32_t)level * 2u) & 0x1ffu;
        draw_scale = (int32_t)read_u32(ADDR(Math_Cosines) + index * 4u) >> 8;
    }

    uint32_t pictures = self + 0x14;
    uint32_t *index_slot = (uint32_t *)(frame + 0x28);

    {
        uint32_t source = read_u32(self + 0x64);
        *index_slot = 0;
        CALL_THIS(read_u32(read_u32(source)), source, index_slot);
    }

    uint32_t index = *index_slot;
    CALL_THIS(read_u32(read_u32(pictures) + 8), pictures, index, 0xffffffffu);
    write_u32(read_u32(pictures + 0x28) + index * 4, 0);

    uint32_t array = read_u32(pictures + 0x60);
    uint32_t picture = read_u32(array + index * 8 + 4);
    uint32_t *width_slot = (uint32_t *)(frame + 0x10);
    uint32_t *height_slot = (uint32_t *)(frame + 0x14);
    CALL_THIS(read_u32(read_u32(picture) + 0x38), picture, width_slot, height_slot);

    uint32_t source = read_u32(self + 0x64);
    int32_t scaled_width = signed_div256((int32_t)((uint32_t)*width_slot * (uint32_t)scale));
    *index_slot = 0;
    *(int32_t *)(frame + 0x1c) = scaled_width;
    int32_t scaled_height = signed_div256((int32_t)((uint32_t)*height_slot * (uint32_t)scale));
    *(int32_t *)(frame + 0x20) = scaled_height;

    CALL_THIS(read_u32(read_u32(source)), source, index_slot);
    index = *index_slot;
    CALL_THIS(read_u32(read_u32(pictures) + 8), pictures, index, 0xffffffffu);
    write_u32(read_u32(pictures + 0x28) + index * 4, 0);

    int32_t width = *(int32_t *)(frame + 0x1c);
    int32_t height = *(int32_t *)(frame + 0x20);
    uint32_t x = (uint32_t)400 - (uint32_t)signed_div2(width);
    uint32_t y = (uint32_t)300 - (uint32_t)signed_div2(height);

    index = *index_slot;
    uint32_t entry = read_u32(read_u32(pictures + 0x60) + index * 8 + 4);

    CALL_THIS(read_u32(read_u32(arg) + 0x48), arg, entry, x, y, (uint32_t)draw_scale, 0,
              (uint32_t)(uintptr_t)(frame + 0x1c), 0);

    uint32_t effect = read_u32((uint32_t)(uintptr_t)(frame + 0x18));
    int32_t finish = (int32_t)read_u32(effect + 0x10);
    if (finish >= 0x140) {
        write_u8(effect + 0x04, 0);
        uint32_t transition = DuelTransition_Instance;
        if (transition != 0) {
            write_u8(transition + 0x05, 0);
        }
    }
}
