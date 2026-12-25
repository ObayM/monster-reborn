#include "../decomp.h"

/* Runs one step of the slot animation: the chosen card is moved into place,
   then the state waits until no card is moving any more. */
GAME_FN(0x40cfa0, CDECLCALL, uint32_t, CardAnim_StepSlot, (void)) {
    uint32_t arg = CardAnim_Arg;
    uint32_t player = arg & 0xff;
    uint32_t place = (arg >> 8) & 0xff;
    uint32_t defense = (arg >> 16) & 0xff;
    uint32_t face_up = (arg >> 24) & 0xff;
    void *views = (void *)Duel_CardViews;
    uint32_t state = GAME_VAR(uint32_t, ADDR(CardAnim_State));

    if (((state >> 8) & 0xff) == 0) {           /* step count run down: start moving the card */
        CardAnim_State = (uint16_t)((state & 0xff) ^ 0x100);
        CALL(Sound_PlayMenu, 6);

        uint32_t spot = defense & 1;
        spot |= face_up * 2;
        spot <<= 13;
        spot |= place & 0x1f;
        spot <<= 1;
        spot |= player & 1;
        place = (uint32_t)(uint16_t)spot;

        return CALL(CardViews_MoveInPlace, views, &place);
    }

    uint32_t moving = CALL(CardViews_AnyCardMoving, views);
    if ((moving & 0xff) == 0) {
        CardAnim_State &= 0xfffeu;
    }
    return moving;
}
