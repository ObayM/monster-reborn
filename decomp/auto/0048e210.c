#include "../types/game.h"
#include "../types/keys.h"
#include "../types/tutorial.h"

/* SharedRef_Set written out for a layer of the stage that has no surface yet, then the surface is returned */
static inline Surface *Stage_Layer(Stage *stage, int32_t number) {
    SharedRef *layer = &stage->layers[number];
    if (!layer->obj) {
        uint32_t created = CALL(Surface_MakeNew);
        VCALL(layer, 4);
        if (created) {
            layer->obj = (void *)(uintptr_t)created;
            layer->prev = layer;
            layer->next = layer;
        }
        VCALL((Surface *)layer->obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
        ((Surface *)layer->obj)->keep_pixels = 1;
    }
    return (Surface *)layer->obj;
}

/* Draws the tutorial menu and starts the chosen lesson, or leaves when the entry after the lessons is picked */
GAME_FN(0x48e210, THISCALL, void, TutorialMenu_Update, (TutorialMenu *self, Surface *screen)) {
    if (self->time < 0x100) {
        CALL_STD(AT_TutorialMenu_DoNothing, screen);
        return;
    }

    CALL(TutorialMenu_HitTest, self);
    CALL(TutorialMenu_HandleKeys, self);
    CALL(ScreenObject_UpdateAll, 1);
    self->bust_up.unknown_24 = VCALL(&self->balloon, SCREEN_OBJECT_IS_ACTIVE) & 0xff;

    uint32_t vtbl = screen->vtbl; /* read before the picture is loaded */
    uint32_t background = CALL(ImageList_Get, &self->pictures, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), screen, background, 0, 0, 0, 0, 0);
    CALL(TutorialMenu_DrawItems, self, screen);
    CALL(ScreenObject_DrawAll, screen, 1);

    uint32_t confirmed = CALL(Keys_IsPressed, ((Game *)self->screen.game)->keys, KEY_CONFIRM);
    if (!(uint8_t)confirmed)
        confirmed = VCALL(&((Game *)self->screen.game)->mouse, MOUSE_IS_PRESSED2);
    if (!(uint8_t)confirmed)
        return;

    int32_t selected = self->selected;
    int32_t item_count = self->item_count;
    if (selected < 0 || selected >= item_count) {
        if (selected != item_count)
            return;
        Surface *layer = Stage_Layer(&((Game *)self->screen.game)->stage, 1);
        VCALL(layer, SURFACE_DRAW, screen, 0, 0, 0, 0, 0);
        CALL(Transition_Start, &((Game *)self->screen.game)->stage, 0x4b, 0x10, 0, 0x100);
        VCALL(self->screen.scenes, 0, 2);
        return;
    }

    if ((uint8_t)VCALL(&self->balloon, SCREEN_OBJECT_IS_ACTIVE))
        return;

    String path = {0};
    /* the string's allocator byte is whatever was there, here the screen's address */
    path.alloc = (uint8_t)(uintptr_t)screen;
    CALL(String_Tidy, &path, 0);
    CALL(String_AssignN, &path, STR(0x5ec89c, "Mege/y/file/tutorial"),
         __builtin_strlen((char *)STR(0x5ec89c, "Mege/y/file/tutorial")));
    uint8_t digit = self->selected + '1';
    CALL(String_AppendFill, &path, 1, ((uint32_t)(uintptr_t)screen & 0xffffff00) | digit);
    CALL(String_AppendN, &path, STR(0x5ebaf8, ".ydr"), __builtin_strlen((char *)STR(0x5ebaf8, ".ydr")));
    CALL(Duel_SetUp, 6, String_Text(&path));

    Surface *layer = (Surface *)(uintptr_t)CALL(Stage_GetLayer, &((Game *)self->screen.game)->stage, 1);
    VCALL(layer, SURFACE_DRAW, screen, 0, 0, 0, 0, 0);
    CALL(Transition_Start, &((Game *)self->screen.game)->stage, 0x13, 0x10, 0, 0x100);
    VCALL(self->screen.scenes, 0, 3);
    CALL(String_Tidy, &path, 1);
}
