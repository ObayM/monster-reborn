#include "../types/duel_field.h"
#include "../types/game.h"
#include "../types/keys.h"
#include "../pictures.h"
#include "../types/scene_stack.h"

/* the DuelTransition object inside DuelField */
struct duel_transition {
    uint32_t vtbl;
    uint8_t covering;
    uint8_t pad_05[7];
    uint32_t level;     /* 0 to 0x100 */
};

static Stage *duel_stage(DuelField *field) {
    return &((Game *)field->game)->stage;
}

static void draw_layer(DuelField *field, int index, uint32_t target) {
    uint32_t layer = CALL(Stage_GetLayer, duel_stage(field), index);
    VCALL(layer, SURFACE_DRAW, target, 0, 0, 0, 0, 0);
}

static void leave_to_next_screen(DuelField *field) {
    CALL(Transition_Start, duel_stage(field), 0x2a, 0x10, 0, 0x100);
}

/* One frame of the duel screen: steps the duel, lays out and draws the cards, and when the duel has
 * ended asks the scene stack for the next screen. */
GAME_FN(0x44dd00, THISCALL, uint32_t, DuelField_Update, (DuelField *field, uint32_t target)) {
    uint32_t step = 0;
    struct duel_transition *transition = (struct duel_transition *)field->transition;

    CALL(DuelField_CloseDonePopup, field);

    if (!transition->covering && !transition->level) {
        CALL(DuelField_UpdateHover, field);
        step = CALL_THIS(AT_Duel_UpdateInputAndStep, &field->duel);
        CALL(Hand_EaseCardPositions);
        CALL(ScreenObject_UpdateAll, field->draw_mask);
        CALL(CardViews_LayOut, &field->cards);
        CALL(ScreenObject_DrawAll, target, field->draw_mask);
    } else if (transition->covering == 1 && transition->level == 0x100) {
        step = CALL_THIS(AT_Duel_UpdateInputAndStep, &field->duel);
        CALL(ScreenObject_UpdateAll, 2);
        CALL(ScreenObject_DrawAll, target, 2);
    }

    CALL(DuelTransition_Draw, transition, target);

    if (step != 0) {
        uint32_t mode = Duel_Mode;
        if (mode - 3 <= 4) {
            if (mode == 4 || mode == 5 || mode == 7 || mode == 6) {
                draw_layer(field, 1, target);
                leave_to_next_screen(field);
                return VCALL(field->scenes, SCENESTACK_GO_TO, (mode == 6) ? SCREEN_TUTORIAL_MENU : SCREEN_TITLE);
            }
            /* mode == 3: a lost network duel fades the screen out, then the connection is dropped */
            if (CALL(Net_IsLost) != 0) {
                Stage *stage;
                draw_layer(field, 1, target);
                draw_layer(field, 2, target);
                stage = duel_stage(field);
                if (!stage->layers[2].obj) {
                    CALL(SharedRef_Set, &stage->layers[2], CALL(Surface_MakeNew));
                    VCALL(stage->layers[2].obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
                    ((Surface *)stage->layers[2].obj)->keep_pixels = 1;
                }
                CALL(Surface_FadeRect, stage->layers[2].obj, 0x80, 0);
                leave_to_next_screen(field);
            }
            CALL(NetPeer_Disconnect);
        }
        return VCALL(field->scenes, SCENESTACK_GO_TO, SCREEN_RESULT);
    }

    if (Duel_Mode == 4 && (CALL(Keys_IsPressed, Keys_Object, 0) & 0xff) != 0) {
        draw_layer(field, 1, target);
    } else {
        uint32_t layer;
        if (CALL(Duel_IsMode5Or7) == 0) return 0;
        if (((GameKeys *)Keys_Object)->idle_frames != 0) {
            if ((VCALL(Mouse_Object, MOUSE_IS_PRESSED2) & 0xff) == 0) {
                uint32_t pressed = VCALL(Mouse_Object, MOUSE_IS_PRESSED1);
                if ((pressed & 0xff) == 0) return pressed;
            }
        }
        layer = whole_screen((uint8_t *)&duel_stage(field)->layers[1]);
        VCALL(layer, SURFACE_DRAW, target, 0, 0, 0, 0, 0);
    }

    leave_to_next_screen(field);
    VCALL(field->scenes, SCENESTACK_GO_TO, SCREEN_TITLE);
    return CALL(Audio_FadeOutEffects, 0);
}
