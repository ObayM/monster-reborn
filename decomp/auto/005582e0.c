#include "../decomp.h"

static uint32_t VtableFn(uint32_t obj, uint32_t slot) {
    return *(uint32_t *)(*(uint32_t *)obj + slot);
}

/* Draws an image with `count` (of 256) of its rows smeared. The mode picks one of four draw functions */
GAME_FN(0x5582e0, CDECLCALL, uint32_t, Wipe_SmearRowsRun,
        (uint32_t image_arg, uint32_t target_arg, uint32_t x, uint32_t y_arg,
         uint32_t count_arg, uint32_t from_end, uint32_t mode, uint32_t extra, uint32_t color_arg))
{
    int32_t count = (int32_t)count_arg;
    uint32_t initial_mode = mode;

    if (count <= 0) {
        return 0;
    }

    if (count >= 0x100 && initial_mode <= 3) {
        switch (initial_mode) {
        case 0:
            return CALL_THIS(VtableFn(target_arg, 0xc), target_arg, image_arg, x, y_arg, 0, 0, color_arg);
        case 1:
            return CALL_THIS(VtableFn(target_arg, 0x8), target_arg, image_arg, x, y_arg, 0, 0, color_arg);
        case 2:
            return CALL_THIS(VtableFn(target_arg, 0x20), target_arg, image_arg, x, y_arg, extra, 0, 0, color_arg);
        case 3:
            return CALL_THIS(VtableFn(target_arg, 0x4c), target_arg, image_arg, x, y_arg, 0, 0, color_arg);
        }
    }

    uint32_t args[9];
    args[0] = image_arg;
    args[1] = target_arg;
    args[2] = x;
    args[3] = y_arg;
    args[4] = count_arg;
    args[5] = from_end;
    args[6] = mode;
    args[7] = extra;
    args[8] = color_arg;

    uint32_t box[8];
    box[0] = ORIG_STACK(uint32_t, 0x10);
    box[1] = ORIG_STACK(uint32_t, 0x14);

    uint32_t image = args[0];
    CALL_THIS(VtableFn(image, 0x38), image, (uint32_t)&args[4], (uint32_t)&args[0]);

    uint32_t target = args[1];
    CALL_THIS(VtableFn(target, 0x38), target, (uint32_t)&box[1], (uint32_t)&box[0]);

    /* args[4] by args[0] is the image's size, box[1] by box[0] the target's */
    uint32_t width = args[4];
    uint32_t height = args[0];

    box[2] = width;
    box[6] = width;
    box[4] = 0;

    int32_t rows = (int32_t)(height * (uint32_t)count) / 256;

    if ((uint8_t)args[5] != 0) {
        box[7] = height;
        box[5] = height - (uint32_t)rows;
    } else {
        box[7] = (uint32_t)rows;
        box[5] = 0;
    }

    uint32_t color = args[8];
    uint32_t y = args[3];

    if (initial_mode <= 3) {
        switch (args[6]) {
        case 0:
            CALL_THIS(VtableFn(target, 0xc), target, image, args[2],
                      box[5] + y, (uint32_t)&box[4], 0, color);
            break;
        case 1:
            CALL_THIS(VtableFn(target, 0x8), target, image, args[2],
                      box[5] + y, (uint32_t)&box[4], 0, color);
            break;
        case 2:
            CALL_THIS(VtableFn(target, 0x20), target, image, args[2],
                      box[5] + y, args[7], (uint32_t)&box[4], 0, color);
            break;
        case 3:
            CALL_THIS(VtableFn(target, 0x4c), target, image, args[2],
                      box[5] + y, (uint32_t)&box[4], 0, color);
            break;
        }
    }

    int32_t top = (int32_t)box[5];
    if (top < 0) {
        return 0;
    }

    int32_t c_bound = (int32_t)args[0];
    if ((int32_t)box[7] > c_bound) {
        return 0;
    }

    uint32_t smear_y;
    if ((uint8_t)args[5] != 0) {
        smear_y = 0;
        box[7] = (uint32_t)top;
        box[5] = (uint32_t)top - 1;
        box[3] = (uint32_t)top + y;
        if ((int32_t)((uint32_t)top - 1) < 0) {
            box[5] = 0;
        }
    } else {
        uint32_t bottom = box[7];
        smear_y = bottom + y;
        box[7] = bottom + 1;
        box[5] = bottom;
        box[3] = box[0] - bottom - y;
        if ((int32_t)bottom < 0) {
            box[5] = 0;
        }
    }

    uint32_t limit = args[0];
    if ((int32_t)box[7] > (int32_t)limit) {
        box[7] = limit;
    }

    uint32_t last_mode = args[6];
    if (last_mode > 3) {
        return 0;
    }

    switch (last_mode) {
    case 0:
        CALL_THIS(VtableFn(target, 0xc), target, image, args[2], smear_y,
                  (uint32_t)&box[4], (uint32_t)&box[2], color);
        break;
    case 1:
        CALL_THIS(VtableFn(target, 0x8), target, image, args[2], smear_y,
                  (uint32_t)&box[4], (uint32_t)&box[2], color);
        break;
    case 2:
        CALL_THIS(VtableFn(target, 0x20), target, image, args[2], smear_y, args[7],
                  (uint32_t)&box[4], (uint32_t)&box[2], color);
        break;
    case 3:
        CALL_THIS(VtableFn(target, 0x4c), target, image, args[2], smear_y,
                  (uint32_t)&box[4], (uint32_t)&box[2], color);
        break;
    }

    return 0;
}
