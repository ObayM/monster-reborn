#include "../types/dialogs.h"
#include "../types/keys.h"
#include "../pictures.h"

/* while the dialog is open, highlights the coin under the pointer and answers with it when it is chosen */
GAME_FN(0x440d70, THISCALL, void, CoinDialog_HandleInput, (CoinDialog *self, void *input)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t vtable, object, object_vtable, picture, coins_vtable, state_array, image_base, image,
             image_vtable;
    uint32_t hit, selected;
    int32_t divisor, coin_size, x_offset, coin, center_x, factor;
    int32_t half_height, center_y, half_size, size, left, right;
    int32_t image_half_height, top, bottom, hit_x, hit_y;

    vtable = FIELD(uint32_t, input, 0x00);
    CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x04), input,
              (uint32_t *)(frame + 0x10), (uint32_t *)(frame + 0x0c));

    FIELD(uint32_t, self, 0x174) = 0xffffffffu;
    vtable = FIELD(uint32_t, self, 0x00);
    if ((uint8_t)CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x18), self) != 0) {
        FIELD(uint32_t, frame, 0x00) = 0;

        object = FIELD(uint32_t, self, 0x138);
        object_vtable = FIELD(uint32_t, (void *)(uintptr_t)object, 0x00);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)object_vtable, 0x00),
                  (void *)(uintptr_t)object, (uint32_t *)(frame + 0x00));

        picture = FIELD(uint32_t, frame, 0x00);
        coins_vtable = FIELD(uint32_t, self, 0xe8);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)coins_vtable, 0x08),
                  (void *)&self->coins, picture, 0xffffffffu);

        state_array = FIELD(uint32_t, self, 0x110);
        FIELD(uint32_t, (void *)(uintptr_t)state_array, picture * 4u) = 0;

        image_base = FIELD(uint32_t, self, 0x148);
        image = FIELD(uint32_t, (void *)(uintptr_t)image_base, picture * 8u + 4u);
        image_vtable = FIELD(uint32_t, (void *)(uintptr_t)image, 0x00);
        CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)image_vtable, 0x38),
                  (void *)(uintptr_t)image,
                  (uint32_t *)(frame + 0x04), (uint32_t *)(frame + 0x18));

        object = FIELD(uint32_t, self, 0xf0);
        divisor = (int32_t)FIELD(uint32_t, (void *)(uintptr_t)object, 0x04);
        coin_size = (int32_t)FIELD(uint32_t, frame, 0x04) / divisor;

        FIELD(uint32_t, frame, 0x08) = 0;
        FIELD(uint32_t, frame, 0x14) = 0;
        FIELD(uint32_t, frame, 0x04) = (uint32_t)coin_size;

        for (;;) {
            x_offset = (int32_t)FIELD(uint32_t, frame, 0x14);
            coin = (int32_t)FIELD(uint32_t, frame, 0x08);

            center_x = (int32_t)((uint32_t)FIELD(uint32_t, self, 0x1c) +
                                 (uint32_t)x_offset - 50u);
            half_height = (int32_t)FIELD(uint32_t, self, 0x30) / 2;
            center_y = (int32_t)((uint32_t)half_height +
                                 FIELD(uint32_t, self, 0x20) - 25u);
            factor = (coin != 0 ? 7 : 0) + 6;
            size = (int32_t)FIELD(uint32_t, frame, 0x04);
            half_size = size / 2;
            left = (int32_t)((uint32_t)center_x - (uint32_t)half_size);
            right = (int32_t)((uint32_t)center_x + (uint32_t)half_size);

            FIELD(uint32_t, frame, 0x28) = (uint32_t)center_y;

            if ((int32_t)FIELD(uint32_t, frame, 0x10) >= left &&
                (int32_t)FIELD(uint32_t, frame, 0x10) < right) {
                image_half_height = (int32_t)FIELD(uint32_t, frame, 0x18) / 2;
                top = (int32_t)((uint32_t)center_y - (uint32_t)image_half_height);
                bottom = (int32_t)((uint32_t)center_y + (uint32_t)image_half_height);

                if ((int32_t)FIELD(uint32_t, frame, 0x0c) >= top &&
                    (int32_t)FIELD(uint32_t, frame, 0x0c) < bottom) {
                    FIELD(uint32_t, frame, 0x00) = 0;

                    object = FIELD(uint32_t, self, 0x138);
                    object_vtable = FIELD(uint32_t, (void *)(uintptr_t)object, 0x00);
                    CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)object_vtable, 0x00),
                              (void *)(uintptr_t)object, (uint32_t *)(frame + 0x00));

                    picture = FIELD(uint32_t, frame, 0x00);
                    coins_vtable = FIELD(uint32_t, self, 0xe8);
                    CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)coins_vtable, 0x08),
                              (void *)&self->coins, picture, 0xffffffffu);

                    state_array = FIELD(uint32_t, self, 0x110);
                    FIELD(uint32_t, (void *)(uintptr_t)state_array, picture * 4u) = 0;

                    image_base = FIELD(uint32_t, self, 0x148);
                    image = FIELD(uint32_t, (void *)(uintptr_t)image_base, picture * 8u + 4u);
                    FIELD(uint32_t, frame, 0x1c) = image;
                    image_vtable = FIELD(uint32_t, (void *)(uintptr_t)image, 0x00);
                    FIELD(uint32_t, frame, 0x20) = image_vtable;

                    image_half_height = (int32_t)FIELD(uint32_t, frame, 0x18) / 2;
                    hit_y = (int32_t)((uint32_t)FIELD(uint32_t, frame, 0x0c) +
                                      (uint32_t)image_half_height -
                                      FIELD(uint32_t, frame, 0x28));

                    size = (int32_t)FIELD(uint32_t, frame, 0x04);
                    hit_x = (int32_t)((uint32_t)factor * (uint32_t)size +
                                      (uint32_t)(size / 2) -
                                      (uint32_t)center_x +
                                      FIELD(uint32_t, frame, 0x10));

                    image_vtable = FIELD(uint32_t, frame, 0x20);
                    hit = CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)image_vtable, 0x6c),
                                    (void *)(uintptr_t)image, hit_x, hit_y);

                    if (hit != 0) {
                        selected = FIELD(uint32_t, frame, 0x08);
                        FIELD(uint32_t, self, 0x174) = selected;

                        vtable = FIELD(uint32_t, input, 0x00);
                        if ((uint8_t)CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x2c),
                                               input) != 0 ||
                            (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0) {
                            FIELD(uint8_t, self, 0x19) = 1;
                            FIELD(uint32_t, self, 0x10) = selected;

                            vtable = FIELD(uint32_t, input, 0x00);
                            CALL_THIS(FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x18), input);
                            CALL(Sound_PlayMenu, 1);
                        }
                    }
                }
            }

            x_offset = (int32_t)((uint32_t)FIELD(uint32_t, frame, 0x14) + 100u);
            coin = (int32_t)((uint32_t)FIELD(uint32_t, frame, 0x08) + 1u);
            FIELD(uint32_t, frame, 0x08) = (uint32_t)coin;
            FIELD(uint32_t, frame, 0x14) = (uint32_t)x_offset;
            if (x_offset >= 200) {
                break;
            }
        }
    }
}
