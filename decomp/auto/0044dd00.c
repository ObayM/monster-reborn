#include "../decomp.h"

/* reads one entry of an object's vtable */
static uint32_t vtable_slot(uint32_t object, int index) {
    return *(uint32_t *)(*(uint32_t *)object + index * 4);
}

/* One frame of the duel screen: steps the duel, lays out and draws the cards, and when the duel has
 * ended asks the scene stack for the next screen. */
GAME_FN(0x44dd00, THISCALL, uint32_t, DuelField_Update, (uint32_t self, uint32_t arg)) {
    uint32_t step = 0;
    uint32_t draw_param = arg;
    uint32_t transition = self + 0x10;   /* the DuelTransition object; reused as the stage below */
    uint32_t game, layer, object, mode;

    CALL(DuelField_CloseDonePopup, self);

    if (FIELD(uint8_t, (void *)self, 0x14) == 0 && FIELD(uint32_t, (void *)transition, 0xc) == 0) {
        CALL(DuelField_UpdateHover, self);
        step = CALL_THIS(AT_Duel_UpdateInputAndStep, self + 0x1300);
        CALL(Hand_EaseCardPositions);
        CALL(ScreenObject_UpdateAll, FIELD(uint32_t, (void *)self, 0x1314));
        CALL(CardViews_LayOut, self + 0x47c);
        CALL(ScreenObject_DrawAll, draw_param, FIELD(uint32_t, (void *)self, 0x1314));
    } else if (FIELD(uint8_t, (void *)transition, 4) == 1 && FIELD(uint32_t, (void *)transition, 0xc) == 0x100) {
        step = CALL_THIS(AT_Duel_UpdateInputAndStep, self + 0x1300);
        CALL(ScreenObject_UpdateAll, 2);
        CALL(ScreenObject_DrawAll, draw_param, 2);
    }

    CALL(DuelTransition_Draw, transition, draw_param);

    if (step != 0) {
        mode = Duel_Mode;
        if (mode - 3 <= 4) {
            if (mode == 4 || mode == 5 || mode == 7 || mode == 6) {
                game = FIELD(uint32_t, (void *)self, 0xc);
                layer = CALL(Stage_GetLayer, game + 0x38c, 1);
                CALL_THIS(vtable_slot(layer, 3), layer, draw_param, 0, 0, 0, 0, 0);
                CALL(Transition_Start, FIELD(uint32_t, (void *)self, 0xc) + 0x38c, 0x2a, 0x10, 0, 0x100);
                object = FIELD(uint32_t, (void *)self, 4);
                return CALL_THIS(vtable_slot(object, 0), object, (mode == 6) ? 9 : 2);
            }
            /* mode == 3: a lost network duel fades the screen out, then the connection is dropped */
            if (CALL(Net_IsLost) != 0) {
                game = FIELD(uint32_t, (void *)self, 0xc);
                layer = CALL(Stage_GetLayer, game + 0x38c, 1);
                CALL_THIS(vtable_slot(layer, 3), layer, draw_param, 0, 0, 0, 0, 0);
                game = FIELD(uint32_t, (void *)self, 0xc);
                layer = CALL(Stage_GetLayer, game + 0x38c, 2);
                CALL_THIS(vtable_slot(layer, 3), layer, draw_param, 0, 0, 0, 0, 0);
                draw_param = FIELD(uint32_t, (void *)self, 0xc) + 0x38c;   /* now the stage */
                if (FIELD(uint32_t, (void *)draw_param, 0x28) == 0) {
                    uint32_t surface = CALL(Surface_MakeNew);
                    CALL(SharedRef_Set, draw_param + 0x24, surface);
                    object = FIELD(uint32_t, (void *)draw_param, 0x28);
                    CALL_THIS(vtable_slot(object, 0x1a), object, 0x320, 0x258, 0);
                    FIELD(uint8_t, (void *)FIELD(uint32_t, (void *)draw_param, 0x28), 0x7a) = 1;
                }
                object = FIELD(uint32_t, (void *)draw_param, 0x28);
                CALL(Surface_FadeRect, object, 0x80, 0);
                CALL(Transition_Start, FIELD(uint32_t, (void *)self, 0xc) + 0x38c, 0x2a, 0x10, 0, 0x100);
            }
            CALL(NetPeer_Disconnect);
        }
        object = FIELD(uint32_t, (void *)self, 4);
        return CALL_THIS(vtable_slot(object, 0), object, 4);
    }

    if (Duel_Mode == 4 &&
        (CALL(Keys_IsPressed, Keys_Object, 0) & 0xff) != 0) {
        game = FIELD(uint32_t, (void *)self, 0xc);
        layer = CALL(Stage_GetLayer, game + 0x38c, 1);
        CALL_THIS(vtable_slot(layer, 3), layer, draw_param, 0, 0, 0, 0, 0);
    } else {
        if (CALL(Duel_IsMode5Or7) == 0) return 0;
        if (FIELD(uint32_t, (void *)Keys_Object, 0x9f8) != 0) {
            uint32_t mouse = (uint32_t)Mouse_Object;
            if ((CALL_THIS(vtable_slot(mouse, 0xb), mouse) & 0xff) == 0) {
                mouse = (uint32_t)Mouse_Object;
                uint32_t state = CALL_THIS(vtable_slot(mouse, 0xa), mouse);
                if ((state & 0xff) == 0) return state;
            }
        }
        transition = FIELD(uint32_t, (void *)self, 0xc) + 0x38c;   /* now the stage */
        if (FIELD(uint32_t, (void *)transition, 0x18) == 0) {
            uint32_t surface = CALL(Surface_MakeNew);
            uint32_t ref = transition + 0x14;
            CALL_THIS(vtable_slot(ref, 1), ref);
            if (surface != 0) {
                FIELD(uint32_t, (void *)ref, 0x4) = surface;
                FIELD(uint32_t, (void *)ref, 0xc) = ref;
                FIELD(uint32_t, (void *)ref, 0x8) = ref;
            }
            object = FIELD(uint32_t, (void *)transition, 0x18);
            CALL_THIS(vtable_slot(object, 0x1a), object, 0x320, 0x258, 0);
            FIELD(uint8_t, (void *)FIELD(uint32_t, (void *)transition, 0x18), 0x7a) = 1;
        }
        object = FIELD(uint32_t, (void *)transition, 0x18);
        CALL_THIS(vtable_slot(object, 3), object, draw_param, 0, 0, 0, 0, 0);
    }

    CALL(Transition_Start, FIELD(uint32_t, (void *)self, 0xc) + 0x38c, 0x2a, 0x10, 0, 0x100);
    object = FIELD(uint32_t, (void *)self, 4);
    CALL_THIS(vtable_slot(object, 0), object, 2);
    return CALL(Audio_FadeOutEffects, 0);
}
