#include "../types/attack_display.h"
#include "../types/card_view.h"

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
