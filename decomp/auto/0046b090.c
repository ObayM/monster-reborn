#include "../types/card_tile.h"
#include "../types/deck_table.h"

/* moves (and turns over) a card on its way to its place by one step. The time goes from 0 to 0x100 */
#define COS(angle) Math_Cosines[(angle) & 0x1ff]

static int away(int a) { return a < 0 ? -a : a; }

static void jump(CardTile *self)
{
    int c = COS(self->time / 2 - 0x80);
    self->x = ((self->peak_x - self->from_x) * c >> 16) + self->from_x;
    self->y = ((self->peak_y - self->from_y) * c >> 16) + self->from_y;
}

GAME_FN(0x46b090, THISCALL, uint32_t, CardTile_Update, (CardTile *self))
{
    if (self->time == 0x100) {
        self->x = self->to_x;
        self->y = self->to_y;
        self->unknown_1d = 0;
        self->face = self->face_wanted;
        if (self->row == DECK_ROW_TRUNK) self->x += TrunkPanel_SlideX;
    } else if (self->motion == TILE_GLIDE) {
        int time = self->time += 0x20, done = 0;
        if (self->x == self->to_x && self->y == self->to_y) done = 1;
        else {
            int c = COS(time / 2 - 0x80);
            self->x = ((self->to_x - self->from_x) * c >> 16) + self->from_x;
            self->y = ((self->to_y - self->from_y) * c >> 16) + self->from_y;
            if (time == 0x100) { self->x = self->from_x = self->to_x; self->y = self->from_y = self->to_y; }
        }
        uint16_t shows = self->face, wanted = self->face_wanted;
        if ((shows ^ wanted) & 0x8000) {
            int next = self->next_card;
            self->turn = shows & 0x8000 ? 0x100 - time : time;
            if (time == 0x80) {
                if ((int)self->card != next && next) { self->sprite.card = next; self->card = next; }
            } else if (time == 0x100) {
                done |= 2;
                self->face = (shows & 0x7fff) | (wanted & 0x8000);
            }
            if (self->spiral_at_turn != -1 && self->turn == self->spiral_at_turn) {
                self->motion = 4;
                self->spiral_at_turn = -1;
            }
        } else done |= 2;
        if (done == 3) self->time = 0x100;
    } else if (self->motion == TILE_BOUNCE) {
        self->time += 0x20;
        if (self->time == 0x100 && away(self->to_x - self->x) < 4 && away(self->to_y - self->y) < 4) {
            self->x = self->to_x;
            self->y = self->to_y;
            self->motion = TILE_GLIDE;
        } else {
            if (self->time == 0x100) CALL(CardTile_AimBounce, self);
            jump(self);
        }
    } else if (self->motion == TILE_SPIRAL) {
        int time = self->time += 8;
        if (time == 0x100) {
            self->x = self->to_x;
            self->y = self->to_y;
            self->angle = self->spin;
            self->motion = TILE_GLIDE;
        } else {
            x87 turn = self->direction * 256.0 / 3.141592653589793 + time * 2;
            int distance = COS(time / 2) * self->peak_y >> 16, c = COS(time / 2 - 0x80);
            self->peak_y = distance;
            self->x = self->to_x - (COS((int)(int64_t)turn) * distance >> 16);
            self->y = self->to_y - (COS((int)(int64_t)turn - 0x80) * distance >> 16);
            self->angle = (0x10000 - c) * self->spin >> 16;
            self->scale = ((self->end_scale - self->start_scale >> 8) * c >> 8) + self->start_scale;
        }
    }
    if (DeckTable_PointedTile == self || self->picked) {
        if (DeckTable_Dragging) self->base.layer += 3000;
        else if (self->row != DECK_ROW_TRUNK && DeckTable_Current->held) self->base.layer = 1999;
    }
    uint32_t result = VCALL(self, TILE_IS_MOVING);
    if ((uint8_t)result) DeckTable_CardsMoving = 1;
    return result;
}
