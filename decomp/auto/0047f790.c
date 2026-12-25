#include "../types/card_album.h"
#include "../types/game_mouse.h"
#include "../types/keys.h"
#include "../pictures.h"
#include "../types/transition.h"

/* one frame of the album: input, drawing, and on confirm or cancel the switch to the trunk view */
GAME_FN(0x47f790, THISCALL, uint32_t, CardAlbum_Update, (CardAlbum *self, uint32_t arg)) {
    if (self->opening < 0x100) {
        return CALL(CardAlbum_FirstFrame, self, arg);
    }
    CALL(CardAlbum_UpdatePointed, self);
    CALL(CardAlbum_HandleKeys, self);
    CALL(ScreenObject_UpdateAll, 1);

    uint32_t clicked = 0;
    if (CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) & 0xff) {
        clicked = CALL(CardAlbum_Click, self) & 0xff;
    } else if (VCALL(Mouse_Object, MOUSE_IS_RELEASED2) & 0xff) {
        clicked = CALL(CardAlbum_Click, self) & 0xff;
    }

    CALL(ScreenObject_DrawAll, arg, 1);
    CALL(CardAlbum_DrawPageArrows, self, arg);
    CALL(CardAlbum_DrawDecorations, self, arg);
    CALL(CardAlbum_DrawCards, self, arg);
    CALL(CardAlbum_DrawCounter, self, arg);

    if (clicked == 0) {
        uint32_t pressed = CALL(Keys_IsPressed, self->game + 0x410, KEY_CANCEL);
        if ((pressed & 0xff) == 0) {
            return pressed;
        }
    }
    CALL(CardAlbum_ReloadTrunk);

    Transition *transition = (Transition *)(self->game + 0x38c);
    SharedRef *ref = &transition->pictures[1];
    if (ref->obj == NULL) {
        uint32_t surface = CALL(Surface_MakeNew);
        CALL_THIS(FIELD(uint32_t, ref->vtbl, 4), ref);
        if (surface != 0) {
            ref->obj = (void *)surface;
            ref->next = ref;
            ref->prev = ref;
        }
        Surface *picture = (Surface *)ref->obj;
        VCALL(picture, SURFACE_CREATE_CLEARED, 0x320, 0x258, 0);
        picture = (Surface *)ref->obj;
        picture->keep_pixels = 1;
    }
    Surface *picture = (Surface *)ref->obj;
    VCALL(picture, SURFACE_DRAW, arg, 0, 0, 0, 0, 0);
    CALL(Transition_Start, self->game + 0x38c, 0x13, 0x10, 0, 0x100);

    uint32_t object = FIELD(uint32_t, self, 4);
    return CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, object, 0), 0), object, 2);
}
