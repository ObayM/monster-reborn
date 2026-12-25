/* The attack animation: starting and steering it */
#include "../types/attack_display.h"
#include "../types/card_view.h"
#include "../types/number_font.h"
#include "../pictures.h"

GAME_EMPTY_INIT(0x413a60, AttackDisplay_StaticInit)

/* Gets the attack animation ready for this player's attack. */
GAME_FN(0x413a90, CDECLCALL, void, AttackDisplay_Begin, (int32_t value)) {
    AttackDisplay *display = AttackDisplay_Instance;
    display->player = value;
    display->state = ATTACK_PICK_ATTACKER;
    display->target_player = (value == 0);
    display->timer = 0;
    display->target_place = -1;
    display->place = -1;
}

/* Hides the sword. */
GAME_FN(0x413ac0, CDECLCALL, uint32_t, AttackDisplay_Hide, (void)) {
    AttackDisplay *self = AttackDisplay_Instance;
    self->state = ATTACK_HIDDEN;
    return (uint32_t)self;
}

/* Back to waiting for an attacker to be picked. */
GAME_FN(0x413ad0, THISCALL, void, AttackDisplay_ClearPick, (void *self)) {
    AttackDisplay *display = AttackDisplay_Instance;
    display->state = ATTACK_PICK_ATTACKER;
    display->timer = 0;
    display->target_place = -1;
    display->place = -1;
}

/* remembers who attacks; restarts the timer if no attacker was set yet */
GAME_FN(0x413af0, CDECLCALL, void, AttackDisplay_SetAttacker, (int32_t value)) {
    AttackDisplay *display = AttackDisplay_Instance;
    int32_t old = display->place;
    display->state = ATTACK_HAS_ATTACKER;
    if (old < 0) {
        display->timer = 0;
    }
    display->place = value;
}

/* puts the attack display into target picking mode */
GAME_FN(0x413b20, CDECLCALL, void, AttackDisplay_AwaitTarget, (void)) {
    AttackDisplay_Instance->state = ATTACK_PICK_TARGET;
}

/* starts the attack flight: clamps the timer and remembers who is attacked */
GAME_FN(0x413b30, CDECLCALL, void, AttackDisplay_SetTarget, (int32_t player, uint32_t place)) {
    AttackDisplay *self = AttackDisplay_Instance;
    int32_t timer = self->timer;
    self->state = ATTACK_FLYING;
    if (timer > 0x80) {
        timer = 0x80;
    }
    self->timer = timer;
    self->target_player = player < 0 ? 1 - self->player : player;
    self->target_place = place;
}

GAME_FN(0x413b80, CDECLCALL, uint32_t, AttackDisplay_IsPlaying, (void)) {
    return VCALL(AttackDisplay_Instance, ATTACKDISPLAY_IS_BUSY) & 0xff;
}

/* cdecl wrapper: forwards its arguments to SetResult on AttackDisplay_Instance */
GAME_FN(0x413ba0, CDECLCALL, uint32_t, AttackDisplay_ShowResult, (uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    return CALL(AttackDisplay_SetResult, (uint32_t)AttackDisplay_Instance, a, b, c, d);
}

/* constructor for the duel screen's attack display: builds its layout, shares the number font,
 * registers itself, then loads duel/effect/attack.txt into the layout */
GAME_FN(0x413bc0, THISCALL, uint8_t *, AttackDisplay_Construct, (AttackDisplay *self))
{
    uint8_t alloc_11 = ORIG_STACK(uint8_t, 0x11);
    uint8_t alloc_12 = ORIG_STACK(uint8_t, 0x12);
    uint8_t alloc_13 = ORIG_STACK(uint8_t, 0x13);
    String attackFile = {0};
    String folderPrefix = {0};
    uint32_t fullPath[4] = {0};
    Layout *pictures = &self->pictures;

    CALL(ScreenObject_Construct, self, 1);
    self->state = 0;
    CALL(AssetList_Construct, pictures);
    pictures->list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &pictures->list.images);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = alloc_11;
    CALL(String_Tidy, &pictures->name, 0);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->number_vtbl = ADDR(NumberFont_Vtable);

    uint32_t users = NumberFont_Users;
    NumberFont_Users = users + 1;
    if (users == 0) {
        Layout *font = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (font != NULL) {
            CALL(ImageList_Construct, font);
            CALL(Vector_ConstructWithAlloc, &font->name, &alloc_11);
            font->list.vtbl = ADDR(Layout_Vtable);
        }
        NumberFont_Pictures = font;
        CALL(ImageList_LoadGameFile, font, STR(0x5eb7d4, "duel/font/number.txt"));
    }

    self->number_digits = 0;
    self->number_width = 10;
    self->vtbl = ADDR(AttackDisplay_Vtable);
    self->layer = 0x108;
    AttackDisplay_Instance = self;

    uint32_t fileString = CALL(String_Construct, &attackFile, STR(0x5eb7bc, "duel/effect/attack.txt"), &alloc_12);
    uint32_t prefixString = CALL(String_Construct, &folderPrefix, STR(0x5eb5e0, "Mege/y/"), &alloc_13);
    CALL(String_Concat, fullPath, prefixString, fileString);

    VCALL(pictures, 0, fullPath[0], fullPath[1], fullPath[2], fullPath[3]);

    Text_Release(folderPrefix.text);
    String_Reset(&folderPrefix);
    Text_Release(attackFile.text);

    for (int32_t i = 0; i < 3; i++) {
        VCALL(pictures, 8, i, 0xffffffff);
    }

    return (uint8_t *)self;
}

/* destructor: resets vtable, decrements global refcount, deletes shared singleton when it reaches zero */
GAME_FN(0x413e90, THISCALL, void, NumberFont_Destruct, (NumberFont *self)) {
    self->vtbl = ADDR(NumberFont_Vtable);
    --NumberFont_Users;
    if (NumberFont_Users == 0 && NumberFont_Pictures != NULL) {
        VCALL(NumberFont_Pictures, IMAGELIST_DELETE, 1);
        NumberFont_Pictures = NULL;
    }
}

/* scalar deleting destructor: resets vtable, releases global refcount, optionally frees object */
GAME_FN(0x413ec0, THISCALL, uint32_t *, NumberFont_Delete, (NumberFont *self, uint32_t flags)) {
    self->vtbl = ADDR(NumberFont_Vtable);
    --NumberFont_Users;
    if (NumberFont_Users == 0 && NumberFont_Pictures != NULL) {
        VCALL(NumberFont_Pictures, IMAGELIST_DELETE, 1);
        NumberFont_Pictures = NULL;
    }

    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t *)self;
}

/* true while the sword is flying, paused or showing the result */
GAME_FN(0x413f10, THISCALL, uint32_t, AttackDisplay_IsBusy, (AttackDisplay *self)) {
    return self->state == ATTACK_FLYING || self->state == ATTACK_PAUSE || self->state == ATTACK_RESULT;
}

GAME_DELETE(0x413f30, AttackDisplay_Delete, AttackDisplay_Destruct)

/* destructor: releases the shared number font, the pictures' file name and the loaded pictures, then the base classes */
GAME_FN(0x413f50, THISCALL, uint32_t, AttackDisplay_Destruct, (AttackDisplay *self)) {
    self->number_vtbl = ADDR(NumberFont_Vtable);

    uint32_t font_users = NumberFont_Users - 1;
    NumberFont_Users = font_users;
    if (font_users == 0) {
        Layout *font = NumberFont_Pictures;
        if (font != NULL) {
            VCALL(font, IMAGELIST_DELETE, 1);
            NumberFont_Pictures = NULL;
        }
    }

    /* the pictures' file name, a std::string released by hand */
    char *name_text = self->pictures.name.text;
    if (name_text != NULL) {
        uint8_t users = *(uint8_t *)(name_text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, name_text - 1);
        } else {
            *(uint8_t *)(name_text - 1) = (uint8_t)(users - 1);
        }
    }
    self->pictures.name.text = NULL;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;

    /* reset the ImageList base of the Layout, then free everything it loaded */
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures.list, 0x7fffffff);

    /* the images vector, an OwnedPtr per picture */
    Vector *images = &self->pictures.list.images;
    uint8_t *first = images->first;

    CALL(OwnVec_DestroyRange, first, images->last);
    images->last = first;

    for (OwnedPtr *pic = (OwnedPtr *)images->first; (uint8_t *)pic != first; pic++)
        CALL(OwnedPtr_Delete, pic, 0);

    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;

    CALL(AssetList_Destruct, &self->pictures.list);
    return CALL(ScreenObject_Destruct, self);
}

/* stores the damage and result flags of both players, then pauses or shows the result */
GAME_FN(0x4140b0, THISCALL, void, AttackDisplay_SetResult, (AttackDisplay *self, uint32_t p0_damage, uint32_t p1_damage, uint32_t p0_flags, uint32_t p1_flags)) {
    self->damage[0] = p0_damage;
    self->flags[0] = p0_flags;
    int32_t target_place = self->target_place;
    self->damage[1] = p1_damage;
    self->flags[1] = p1_flags;
    self->timer = 0;
    if (target_place != -1) {
        int32_t defender = (self->player == 0) ? 1 : 0;
        if ((self->flags[defender] & 2) == 0 && self->damage[defender] == 0) {
            self->state = ATTACK_PAUSE;
            return;
        }
    }
    self->state = ATTACK_RESULT;
}

/* state machine step: advances state and timer, and when the attack lands fires the hit effects and the life point changes */
GAME_FN(0x414110, THISCALL, void, AttackDisplay_Update, (AttackDisplay *self)) {
    int32_t state = self->state;
    switch (state) {
    case ATTACK_PICK_TARGET:
        if (self->timer >= 0x80) return;
        self->timer += 0x10;
        return;
    case ATTACK_FLYING: {
        int32_t time = self->timer + 0x10;
        self->timer = time;
        if (time < 0x200) return;
        self->state = state + 1;
        return;
    }
    case ATTACK_PAUSE: {
        int32_t time = self->timer + 0x10;
        self->timer = time;
        if (time != 0x200) return;
        self->timer = 0;
        self->state = state + 1;
        return;
    }
    case ATTACK_RESULT: {
        if (self->timer == 0) {
            uint8_t hit = 0;
            if (self->target_place != -1) {
                uint32_t flags = self->flags[self->player == 0];
                if ((flags & 2) != 0 || (uint8_t)(flags & 0x1c) == 4) {
                    CardView *view = (CardView *)CALL(CardViews_Get, self->target_player, 0, self->target_place);
                    if (view) {
                        view->effect = 2;
                        view->effect_timer = 0x100;
                    }
                    hit = 1;
                }
            }
            {
                int32_t side = self->player;
                uint32_t flags = self->flags[side];
                if ((flags & 2) != 0 || (uint8_t)(flags & 0x1c) == 4) {
                    CardView *view = (CardView *)CALL(CardViews_Get, (uint32_t)side, 0, self->place);
                    if (view) {
                        view->effect = 2;
                        view->effect_timer = 0x100;
                    }
                    hit = 1;
                }
            }
            for (int32_t i = 0; i < 2; i++) {
                int32_t amount = self->damage[i];
                if (amount != 0) {
                    uint32_t side = self->player;
                    uint32_t who = side;
                    uint32_t where;
                    if ((uint32_t)i != side) who = self->target_player;
                    if ((uint32_t)i == side) where = self->place;
                    else where = self->target_place;
                    if (self->target_place == -1) where = 0xffffffff;
                    uint32_t flags = self->flags[i];
                    if (flags & 8) {
                        who ^= 1;
                        where = 0xffffffff;
                    }
                    if (flags & 0x10) where = 0xffffffff;
                    CALL(LifeDisplay_Change, (who << 6) + (uint32_t)DuelField_Instance + 0xe68, (uint32_t)(-amount), where, 1);
                    hit = 0;
                }
            }
            if (hit) {
                CALL(Sound_Play, 0x10000009, 0);
            }
        }
        {
            int32_t time = self->timer + 8;
            self->timer = time;
            if (time == 0x100) {
                int32_t next = self->state;
                self->timer = 0;
                self->state = next + 1;
            }
        }
        return;
    }
    default:
        return;
    }
}

struct point { int x, y; };

#define NOT_ON_SCREEN (~Duel_Seats & 1)

/* where a line that goes (x, y) to the right and up points: 0x200 is a full turn */
#define ANGLE(x, y, half_turn) (int)(int64_t)(atan2l(x, y) * GAME_VAR(double, half_turn) / Math_Pi)
#define TURN ADDR(Sprite_Turn)        /* 256 */
#define TURN_BACK ADDR(Sprite_TurnBack)   /* -256 */
#define DRAW_TURNED(which, x, y, angle, size, alpha) CALL(Sprite_DrawBlendedRotated, dst, which, x, y, angle, size, size, alpha)

static struct point screen_pos(int player, int place)
{
    uint64_t at = CALL64(Place_GetScreenPos, player, 0, place);
    return (struct point){ (uint32_t)at, at >> 32 };
}

static uint32_t sword(AttackDisplay *self, int i)
{
    return picture(&self->pictures, &i);
}

static void draw_sword(AttackDisplay *self, uint32_t dst, int x, int y, int angle)
{
    uint32_t pic = sword(self, 0);
    CALL(Sprite_DrawRotScaled, dst, pic, x, y, angle, 0x10000, 0x10000, 0);
}

/* the swords on monsters that can attack, the one that points at the mouse, and its flight to the target */
GAME_FN(0x4142c0, THISCALL, void, AttackDisplay_Draw, (AttackDisplay *self, uint32_t dst))
{
    struct point to = { 0, 0 }, from;
    if (self->state) {
        if (self->target_place >= 0) {
            to = screen_pos(self->target_player, self->target_place);
        } else {
            int up = self->player != (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1);
            to = (struct point){ GAME_VAR(int, 0x5db570), up ? 0x218 : 0x40 };
        }
        for (int i = 0; i < 5; i++) {
            struct point at = screen_pos(self->player, i);
            if (!(uint16_t)CALL(Card_IdAt, self->player, 0, i) || !(uint8_t)CALL(CardViews_IsSettled, self->player, 0, i)) continue;
            if (self->state > 2 && self->state < 6 && i == self->place || !CALL(Monster_CanAttack, self->player, i, 1)) continue;
            uint32_t pic = sword(self, 0);
            DRAW_TURNED(pic, at.x, at.y, (self->player == NOT_ON_SCREEN) << 8, 0x10000, 0xa0);
        }
    }
    switch (self->state) {
    case 3: {
        int x, y;
        from = screen_pos(self->player, self->place);
        CALL_THIS(VIRTUAL(Mouse_Object, 4), Mouse_Object, &x, &y);
        draw_sword(self, dst, from.x, from.y,
                   ANGLE(x - from.x, from.y - y, TURN) * (self->timer > 0x80 ? 0x80 : self->timer) / 0x80);
        return;
    }
    case 4: {
        int t, angle;
        from = screen_pos(self->player, self->place);
        t = self->timer;
        if (t <= 0x80) {
            if (self->target_player == NOT_ON_SCREEN)
                angle = ANGLE(to.x - from.x, from.y - to.y, TURN) * self->timer / 0x80;
            else
                angle = 0x100 + ANGLE(to.x - from.x, to.y - from.y, TURN_BACK) * self->timer / 0x80;
            draw_sword(self, dst, from.x, from.y, angle);
            return;
        }
        if (t == 0x90) CALL(Sound_Play, 0x10000006, 0);
        t = self->timer;
        if (t < 0x100) {
            int done = 0x100 - (EASE(t - 0x80) >> 8), left = 0x100 - done;
            int x = (left * from.x + done * to.x) / 0x100;
            int y = (done * to.y + left * from.y) / 0x100;
            draw_sword(self, dst, x, y, ANGLE(to.x - x, y - to.y, TURN));
        } else if (t < 0x200) {
            int alpha = (0x200 - t) * 2, size = (t - 0x100) << 9;
            uint32_t pic = sword(self, 2);
            DRAW_TURNED(pic, to.x, to.y, 0, size, alpha);
            angle = ANGLE(to.x - from.x, from.y - to.y, TURN);
            pic = sword(self, 1);
            DRAW_TURNED(pic, to.x, to.y, angle, 0x10000, alpha);
        }
        return;
    }
    case 6: {
        if (self->timer >= 0x100) return;
        int w, h, i = 3, t;
        to = screen_pos(self->target_player, self->target_place);
        int width = CardArt_MiniWidth, height = CardArt_MiniHeight;
        if (FIELD(uint8_t, &self->flags[self->player == 0], 0) & 1) {
            int was = width;
            width = height;
            height = was;
        }
        uint32_t pic = picture(&self->pictures, &i);
        PICTURE_SIZE(pic, &w, &h);
        t = self->timer;
        int x = to.x - width / 2, y = to.y - height / 2;
        struct rect part = { x, y, x + width, y + height };
        x = ((to.x + width / 2) * (0x100 - t) + (x - w) * t) / 0x100;
        y = to.y - h / 2;
        i = 3;
        pic = picture(&self->pictures, &i);
        CALL_THIS(VIRTUAL(dst, 0x9c), dst, pic, x, y, 0, 0, &part);
    }
    }
}
