#include "../decomp.h"

/* moves (and turns over) a card on its way to its place by one step. The time at 0x80 goes from 0 to 0x100 */
#define COS(angle) (&GAME_VAR(int, ADDR(Math_Cosines)))[(angle) & 0x1ff]
#define X FIELD(int, self, 0x54)
#define Y FIELD(int, self, 0x58)
#define FROM_X FIELD(int, self, 0x5c)
#define FROM_Y FIELD(int, self, 0x60)
#define TO_X FIELD(int, self, 0x64)
#define TO_Y FIELD(int, self, 0x68)
#define TIME FIELD(int, self, 0x80)
#define MODE FIELD(int, self, 0x20)
static int away(int a) { return a < 0 ? -a : a; }
static void jump(uint8_t *self)
{
    int c = COS(TIME / 2 - 0x80);
    X = ((FIELD(int, self, 0x24) - FROM_X) * c >> 16) + FROM_X;
    Y = ((FIELD(int, self, 0x28) - FROM_Y) * c >> 16) + FROM_Y;
}
GAME_FN(0x46b090, THISCALL, uint32_t, CardTile_Update, (uint8_t *self))
{
    if (TIME == 0x100) {
        X = TO_X;
        Y = TO_Y;
        self[0x1d] = 0;
        FIELD(uint16_t, self, 0x6c) = FIELD(uint16_t, self, 0x6e);
        if (FIELD(int, self, 0x18) == 3) X += GAME_VAR(int, ADDR(TrunkPanel_SlideX));
    } else if (MODE == 0) {
        int time = TIME += 0x20, done = 0;
        if (X == TO_X && Y == TO_Y) done = 1;
        else {
            int c = COS(time / 2 - 0x80);
            X = ((TO_X - FROM_X) * c >> 16) + FROM_X;
            Y = ((TO_Y - FROM_Y) * c >> 16) + FROM_Y;
            if (time == 0x100) { X = FROM_X = TO_X; Y = FROM_Y = TO_Y; }
        }
        uint16_t shows = FIELD(uint16_t, self, 0x6c), will = FIELD(uint16_t, self, 0x6e);
        if ((shows ^ will) & 0x8000) {
            int next = FIELD(int, self, 0x48);
            FIELD(int, self, 0x74) = shows & 0x8000 ? 0x100 - time : time;
            if (time == 0x80) { if (FIELD(int, self, 0x50) != next && next) FIELD(int, self, 0x50) = FIELD(int, self, 0x14) = next; }
            else if (time == 0x100) { done |= 2; FIELD(uint16_t, self, 0x6c) = (shows & 0x7fff) | (will & 0x8000); }
            if (FIELD(int, self, 0x70) != -1 && FIELD(int, self, 0x74) == FIELD(int, self, 0x70)) { MODE = 4; FIELD(int, self, 0x70) = -1; }
        } else done |= 2;
        if (done == 3) TIME = 0x100;
    } else if (MODE == 1) {
        TIME += 0x20;
        if (TIME == 0x100 && away(TO_X - X) < 4 && away(TO_Y - Y) < 4) { X = TO_X; Y = TO_Y; MODE = 0; }
        else { if (TIME == 0x100) CALL(CardTile_AimBounce, self); jump(self); }
    } else if (MODE == 2) {
        int time = TIME += 8;
        if (time == 0x100) { X = TO_X; Y = TO_Y; FIELD(int, self, 0x7c) = FIELD(int, self, 0x38); MODE = 0; }
        else {
            x87 turn = FIELD(double, self, 0x30) * 256.0 / 3.141592653589793 + time * 2;
            int far = COS(time / 2) * FIELD(int, self, 0x28) >> 16, c = COS(time / 2 - 0x80);
            FIELD(int, self, 0x28) = far;
            X = TO_X - (COS((int)(int64_t)turn) * far >> 16);
            Y = TO_Y - (COS((int)(int64_t)turn - 0x80) * far >> 16);
            FIELD(int, self, 0x7c) = (0x10000 - c) * FIELD(int, self, 0x38) >> 16;
            FIELD(int, self, 0x78) = ((FIELD(int, self, 0x3c) - FIELD(int, self, 0x40) >> 8) * c >> 8) + FIELD(int, self, 0x40);
        }
    }
    if (GAME_VAR(uint8_t *, ADDR(DeckTable_PointedTile)) == self || FIELD(int, self, 0x44)) {
        if (DeckTable_Dragging) FIELD(int, self, 0xc) += 3000;
        else if (FIELD(int, self, 0x18) != 3 && FIELD(uint32_t, (uint32_t)DeckTable_Current, 0xbf4)) FIELD(int, self, 0xc) = 1999;
    }
    uint32_t r = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 4), self);
    if ((uint8_t)r) DeckTable_CardsMoving = 1;
    return r;
}
