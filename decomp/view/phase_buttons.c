/* The six phase buttons */
#include "../types/duel.h"
#include "../types/game_mouse.h"
#include "../types/phase_buttons.h"
#include "../pictures.h"

/* Text_Release() taking the address as a number, which is what this function needs to compile as before */
static void Release_Path(uint32_t text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = (uint8_t)(count - 1);
    }
}

/* builds the phase buttons with the banner inside them and loads duel/phase/phase.txt */
GAME_FN(0x481040, THISCALL, PhaseButtons *, PhaseButtons_Construct, (PhaseButtons *self, uint32_t player)) {
    String file, directory, path;
    uint32_t file_allocator = player;
    uint8_t directory_allocator[4];

    CALL(ScreenObject_Construct, self, 1);
    CALL(PhaseName_Construct, &self->name);

    Layout *pictures = &self->pictures;
    CALL(AssetList_Construct, &pictures->list);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = (uint8_t)player;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);

    self->player = player;
    self->phase = -1;
    self->clicked = -1;
    self->base.vtbl = ADDR(PhaseButtons_Vtable);

    Phase_Buttons = (uint32_t)self;
    self->base.layer = 0xf0;

    /* the allocator byte the original never wrote, then the bytes of self */
    directory_allocator[0] = ORIG_STACK(uint8_t, 0x13);
    directory_allocator[1] = (uint8_t)(uint32_t)self;
    directory_allocator[2] = (uint8_t)((uint32_t)self >> 8);
    directory_allocator[3] = (uint8_t)((uint32_t)self >> 16);

    uint32_t file_string = CALL(String_Construct, &file, STR(0x5ec788, "duel/phase/phase.txt"), &file_allocator);
    uint32_t directory_string = CALL(String_Construct, &directory, STR(0x5eb5e0, "Mege/y/"), &directory_allocator);
    CALL(String_Concat, &path, directory_string, file_string);

    VCALL(pictures, 0, FIELD(uint32_t, &path, 0), path.text, path.length, path.room);

    Release_Path((uint32_t)directory.text);
    uint32_t file_text = (uint32_t)file.text;
    String_Reset(&directory);
    Release_Path(file_text);

    self->glow = 0x100;
    self->reveal = 0x200;
    return self;
}

GAME_DELETE(0x4811d0, PhaseButtons_Delete, DuelPhase_DestructParts)

/* shows the phase on the buttons that are on screen */
GAME_FN(0x4811f0, CDECLCALL, uint32_t, PhaseButtons_ShowCurrent, (uint32_t id, uint32_t param)) {
    return CALL(PhaseButtons_Show, Phase_Buttons, id, param);
}

/* whether the buttons on screen are still busy */
GAME_FN(0x481210, CDECLCALL, uint32_t, PhaseButtons_IsCurrentBusy, (void)) {
    uint32_t is_active = VCALL((void *)Phase_Buttons, SCREEN_OBJECT_IS_ACTIVE);
    return (is_active & 0xff) == 1;
}

GAME_FN(0x481230, THISCALL, void, PhaseButtons_Show, (PhaseButtons *self, uint32_t id, uint32_t param)) {
    if (self->player != id) {
        self->reveal = 0;
        CALL(PhaseName_ShowTurn, &self->name, id);
        CALL(Sound_Play, 0x10000005, 0);
        self->player = id;
        self->phase = param;
        return;
    }
    CALL(PhaseName_Show, &self->name, id, param);
    self->phase = param;
    self->player = id;
    self->glow = 0;
}

/* the names have all come in and the buttons have glowed long enough */
GAME_FN(0x4812b0, THISCALL, uint32_t, PhaseButtons_IsAnimating, (PhaseButtons *self)) {
    if (self->reveal >= 0x200 && self->glow >= 0x80) {
        return 0;
    }
    return 1;
}

/* checks 6 timed entries against the current clock pair; returns the first one in the 3..56 window, else -1 */
GAME_FN(0x4812e0, THISCALL, int32_t, PhaseButtons_HitTest, (void *self)) {
    int32_t clock_a = 0, clock_b = 0;
    uint32_t *vtbl = *(uint32_t **)self;
    if ((uint8_t)CALL_THIS(vtbl[1], self) != 0)
        return -1;
    void *mouse = GAME_VAR(void *, ADDR(Mouse_Object));
    uint32_t *mouse_vtbl = *(uint32_t **)mouse;
    CALL_THIS(mouse_vtbl[1], mouse, &clock_a, &clock_b);
    int32_t *entry = (int32_t *)(FIELD(uint32_t, self, 0xc0) + 4);
    clock_a += *entry / -1000;
    if (clock_a < 0 || clock_a >= 0x1d)
        return -1;
    for (int32_t index = 0; index < 6; index++) {
        int32_t elapsed = clock_b - (*entry % 1000);
        if (elapsed >= 3 && elapsed < 0x39)
            return index;
        entry += 2;
    }
    return -1;
}

/* one step of the buttons' reveal and glow animation */
GAME_FN(0x481370, THISCALL, void, PhaseButtons_Update, (PhaseButtons *self)) {
    int32_t reveal = self->reveal;
    if (reveal < 0x200) {
        reveal += 8;
        self->reveal = reveal;
        if (reveal == 0x200) {
            VCALL(&self->pictures, 0x14, 0);
            if (self->phase != -1) {
                CALL(PhaseName_Show, &self->name, self->player, self->phase);
                self->glow = 0;
            }
        }
    } else {
        int32_t glow = self->glow;
        if (glow < 0x100) {
            if (self->phase == PHASE_BATTLE && glow >= 0x40 && glow < 0x80)
                self->glow = glow + 4;
            else
                self->glow = glow + 8;
            return;
        }
        glow += 8;
        self->glow = glow;
        if (glow >= 0x400)
            self->glow = 0x100;
    }
}

/* draws the names of the turn's six phases: they come in one after the other, then the one it is glows */
GAME_FN(0x481420, THISCALL, void, PhaseButtons_Draw, (PhaseButtons *self, uint32_t dst))
{
#define DRAW_GLOW(alpha) CALL_THIS(VIRTUAL(dst, 0x18), dst, pic, x, y, alpha, &lit, 0, 0)
    Layout *pictures = &self->pictures;
    int mine = self->player == (~Duel_Seats & 1), i = 0, time;
    uint32_t pic = picture(pictures, &i);
    int w = FIELD(int, pic, 0x20) / 2, h = FIELD(int, pic, 0x24) / 2;

    if (self->reveal < 0x200) {
        for (int k = 0; k < 6; k++) {
            int offset = FIELD(int, pictures->list.names, k * 8 + 4), x = offset / 1000, y = offset % 1000;
            struct rect part;
            time = self->reveal - k * 0x18 - 0x40;
            if (time < 0) {
                int top = mine ? 0 : h;
                part = (struct rect){ 0, top, w, top + h };
                i = k;
            } else {
                if (time > 0x40) time = 0x40;
                int left = (8 - time / 8) * w;
                part = (struct rect){ left, 0, left + w, h };
                i = k + (mine + 1) * 6;
            }
            pic = picture(pictures, &i);
            DRAW_PART(dst, pic, x, y, &part, 0);
        }
        return;
    }

    int top = mine ? h : 0;
    struct rect dark = { 0, top, w, h + top }, lit = { w, top, w + w, h + top };
    for (int k = 0; k < 6; k++) {
        int offset = FIELD(int, pictures->list.names, k * 8 + 4), x = offset / 1000, y = offset % 1000;
        if (k == self->phase) {
            time = self->glow;
            if (time >= 0x80 && time < 0x100) {
                i = k;
                pic = picture(pictures, &i);
                DRAW_PART(dst, pic, x, y, &lit, 0);
                continue;
            }
            uint32_t alpha = 0;
            if (time >= 0x100) alpha = time < 0x300 ? __builtin_abs(EASE((time - 0x100) / 2) >> 9) + 0x7f : 0xff;
            i = k;
            pic = picture(pictures, &i);
            DRAW_PART(dst, pic, x, y, &dark, 0);
            i = k;
            pic = picture(pictures, &i);
            if (time < 0x80) alpha = (uint8_t)(FIELD(uint8_t, self, 0x14c) << 1);
            DRAW_GLOW(alpha);
        } else if (k == self->clicked) {
            i = k;
            pic = picture(pictures, &i);
            DRAW_PICTURE(dst, pic, x, y, &dark);
            struct rect mark = { dark.left, dark.top + 3, dark.left + 0x1d, dark.top + 0x39 };
            i = k;
            pic = picture(pictures, &i);
            CALL_THIS(VIRTUAL(dst, 0xac), dst, pic, x + mark.left, y + mark.top, 0x40, &mark, 0, 0);
            self->clicked = -1;
        } else {
            i = k;
            pic = picture(pictures, &i);
            DRAW_PART(dst, pic, x, y, &dark, 0);
        }
    }
}

/* the phase whose button was just clicked, or -1 */
GAME_FN(0x481a10, CDECLCALL, uint32_t, Phase_GetClicked, (void)) {
    return CALL(PhaseButtons_GetClicked, Phase_Buttons);
}

/* picks a phase button from the current phase, and only returns it while the mouse check passes */
GAME_FN(0x481a20, THISCALL, int32_t, PhaseButtons_GetClicked, (PhaseButtons *self)) {
    int32_t hit;
    self->clicked = -1;
    hit = (int32_t)CALL(PhaseButtons_HitTest, self);
    if (self->phase == 2 && hit == 3) {
        if (CALL(Player_CanBattle, GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1) != 0) {
            self->clicked = hit;
        }
    }
    if (self->phase == 3 && hit == 4) {
        self->clicked = hit;
    } else if (hit == 5) {
        self->clicked = hit;
    }
    {
        GameMouse *mouse = Mouse_Object;
        uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, mouse, 0), 0x2c);
        uint32_t res = CALL_THIS(fn, mouse);
        if ((res & 0xff) != 0) {
            return self->clicked;
        }
    }
    return -1;
}

GAME_EMPTY_INIT(0x481aa0, PhaseButtons_StaticInit)
