#include "../types/keys.h"
#include "../types/panel.h"
#include "../pictures.h"

#define KEYS (uint32_t)Keys_Object
#define PRESSED(key) (uint8_t)CALL(Keys_IsPressed, KEYS, key)
#define HELD(key) (uint8_t)CALL(Keys_IsHeld, KEYS, key)
#define INT(off) FIELD(int, self, off)
#define LEFT INT(0x26c)
#define TOP INT(0x270)
#define HELD_FOR INT(0x284)
#define CHOSEN INT(0x268)       /* the line of the list */
#define FOCUS INT(0xfe8)        /* 0 the list, 1 its button, 2 and 3 the panels */
#define PANEL ((Panel *)self)
#define LIST (self + 0xf0)
#define PANEL_A ((Button *)(self + 0xdf4))
#define PANEL_B ((Button *)(self + 0xebc))

static int repeats(uint8_t *self, int key) { return PRESSED(key) || HELD(key) && HELD_FOR > 10; }

static void line_up(uint8_t *self)
{
    if (CHOSEN <= (int)CALL_THIS(VIRTUAL(LIST, 0x2c), LIST) && LIST[0x3c]) INT(0x144) -= INT(0x144) > INT(0x148);
    if (CHOSEN > 0) CHOSEN--;
}

static void line_down(uint8_t *self)
{
    int top = CALL_THIS(VIRTUAL(LIST, 0x2c), LIST);
    if (CHOSEN >= top + 5 && LIST[0x3c]) INT(0x144) += INT(0x144) < INT(0x14c);
    int lines = INT(0xdc8) ? (INT(0xdcc) - INT(0xdc8)) >> 4 : 0;
    if (CHOSEN < lines - 1) CHOSEN++;
}

static void show_chosen(uint8_t *self)
{
    CALL(ListScreen_TakeChosenName, self);
    CALL(ListScreen_PointAtRow, self, CHOSEN);
}

static void place_panel(uint8_t *self, Button *panel)
{
    int at = FIELD(int, panel->pictures.list.names, 4);
    CALL_THIS(VIRTUAL(panel, BUTTON_SET_POS), panel, at / 1000 + LEFT, at % 1000 + TOP);
    CALL_THIS(VIRTUAL(panel, BUTTON_SET_OFFSET), panel, -LEFT, -TOP);
}

/* puts the mouse in the middle of a panel */
static void go_to_panel(uint8_t *self, Button *panel, int focus)
{
    int w, h;
    FOCUS = focus;
    uint32_t pic = CALL(ImageList_Get, &panel->pictures.list, 0);
    PICTURE_SIZE(pic, &w, &h);
    CALL(PointerGlide_Start, Pointer_Object, panel->x + w / 2, panel->y + h / 2);
    self[0x2bc] = 0;
}

/* a frame of the screen with a list to scroll and two panels: keys, mouse, and what was chosen */
GAME_FN(0x472560, THISCALL, void, ListScreen_Update, (uint8_t *self))
{
    CALL(ListScreen_UpdateAnswer, self);
    CALL(Panel_GetPosition, self, &LEFT, &TOP);
    if (INT(0xfb8) || INT(0xfc8) || INT(0xfd8)) return;
    guest_shift(-4);   /* ebp is only saved from here on */
    CALL_THIS(VIRTUAL(LIST, 4), LIST, LEFT + 0x115, TOP + 0x49);
    CALL(ListScreen_HandleWheel, self);
    place_panel(self, PANEL_A);
    place_panel(self, PANEL_B);
    CALL_THIS(VIRTUAL(PANEL_A, BUTTON_UPDATE), PANEL_A);
    CALL_THIS(VIRTUAL(PANEL_B, BUTTON_UPDATE), PANEL_B);
    int under_mouse = CALL(ListScreen_HitTest, self);
    uint32_t pad = CALL(KeyBindings_GetDevice, KEYS, 0);
    if ((uint8_t)CALL_THIS(VIRTUAL(pad, 0xc), pad, 0xf)) {
        if (HELD(KEY_SHIFT)) { if (!FOCUS--) FOCUS = 3; }
        else FOCUS = (FOCUS + 1) % 4;
        CALL(ListScreen_SetFocus, self, FOCUS, 1);
        if (!FOCUS) CALL(ListScreen_PointAtRow, self, CHOSEN);
    }
    if ((uint8_t)CALL_THIS(VIRTUAL(PANEL->mouse, 0x2c), PANEL->mouse)) CALL(ListScreen_SetFocus, self, under_mouse, 0);
    CALL(TextInput_HandleKeys, self + 0x2a8);
    if (under_mouse >= 0 && under_mouse <= 1) PANEL->dragging = 0;
    if (!(uint8_t)CALL_THIS(VIRTUAL(self, PANEL_IS_ANIMATING), self)) {
        switch (FOCUS) {
        case 0:
            HELD_FOR = HELD(KEY_UP) || HELD(KEY_DOWN) || HELD(KEY_RIGHT) || HELD(KEY_LEFT) ? (HELD_FOR + 1) & 0xff : 0;
            if (repeats(self, KEY_UP)) { line_up(self); show_chosen(self); }
            if (repeats(self, KEY_DOWN)) { line_down(self); show_chosen(self); }
            if (repeats(self, KEY_RIGHT)) { for (int i = 0; i < 6; i++) line_down(self); show_chosen(self); }
            if (repeats(self, KEY_LEFT)) { for (int i = 0; i < 6; i++) line_up(self); show_chosen(self); }
            break;
        case 1:
            if (PRESSED(KEY_RIGHT)) CALL(Panel_PointAtNextButton, self);
            if (PRESSED(KEY_LEFT)) CALL(Panel_PointAtPrevButton, self);
            break;
        case 2: if (PRESSED(KEY_RIGHT) || PRESSED(KEY_LEFT)) go_to_panel(self, PANEL_B, 3); break;
        case 3: if (PRESSED(KEY_RIGHT) || PRESSED(KEY_LEFT)) go_to_panel(self, PANEL_A, 2);
        }
        if (PANEL_A->clicked || !under_mouse && PANEL->unknown_d8 || (FOCUS == 1 || !FOCUS) && PRESSED(KEY_CONFIRM)) {
            if (INT(0x2c8)) {
                PANEL->dragging = 0;
                INT(0x264)++;
                CALL(Sound_Play, 0x10000001, 0);
            } else CALL(Sound_Play, 0x10000003, 0);
        }
        if (PANEL_B->clicked || (uint8_t)CALL_THIS(VIRTUAL(PANEL->mouse, 0x28), PANEL->mouse) || PRESSED(0)) {
            if (!PANEL->unknown_c8 && !(uint8_t)CALL_THIS(VIRTUAL(self, PANEL_IS_ANIMATING), self)) {
                PANEL->progress = 0;
                PANEL->state = PANEL_CLOSING;
                CALL(PointerGlide_Start, Pointer_Object, PANEL->return_x, PANEL->return_y);
            }
            CALL(Sound_Play, 0x10000002, 0);
        }
    }
    CALL(Panel_Update, self);
}
