#include "../decomp.h"

/* destructor: resets vtables, releases shared refcounted statics, destroys members and base */
GAME_FN(0x4188f0, THISCALL, uint32_t, CardView_Destruct, (uint32_t *self)) {
    uint32_t p;
    uint32_t *obj;

    self[0] = ADDR(CardView_Vtable);
    GAME_VAR(int32_t, ADDR(CardView_Refs)) = GAME_VAR(int32_t, ADDR(CardView_Refs)) - 1;
    if (GAME_VAR(int32_t, ADDR(CardView_Refs)) == 0) {
        p = CardView_BackPictures;
        if (p != 0) {
            CALL(CardArt_Destruct, p);
            CALL(Mem_Free, p);
            CardView_BackPictures = 0;
        }
        obj = GAME_VAR(uint32_t *, ADDR(CardView_Icons));
        if (obj != 0) {
            CALL_THIS(((uint32_t *)*obj)[0x34 / 4], obj, 1);
            CardView_Icons = (Layout *)(0);
        }
    }
    self[0xac / 4] = ADDR(NumberFont_Vtable);
    GAME_VAR(int32_t, ADDR(NumberFont_Users)) = GAME_VAR(int32_t, ADDR(NumberFont_Users)) - 1;
    if (GAME_VAR(int32_t, ADDR(NumberFont_Users)) == 0) {
        obj = GAME_VAR(uint32_t *, ADDR(NumberFont_Pictures));
        if (obj != 0) {
            CALL_THIS(((uint32_t *)*obj)[0x34 / 4], obj, 1);
            NumberFont_Pictures = (Layout *)(0);
        }
    }
    CALL(CardArt_Destruct, (uint8_t *)self + 0x54);
    return CALL(ScreenObject_Destruct, self);
}
