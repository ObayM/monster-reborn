#include "../decomp.h"

/* destructor: resets vtable at +0x10, drops a global refcount and frees two shared objects when it reaches zero, then calls base destructor */
GAME_FN(0x464b50, THISCALL, uint32_t, CardTile_Destruct, (uint32_t *self)) {
    FIELD(uint32_t, self, 0x10) = ADDR(CardArt_Vtable);
    GAME_VAR(int32_t, ADDR(CardArt_Users)) = GAME_VAR(int32_t, ADDR(CardArt_Users)) - 1;
    if (GAME_VAR(int32_t, ADDR(CardArt_Users)) == 0) {
        if (GAME_VAR(uint32_t *, ADDR(CardArt_FullList)) != 0) {
            uint32_t *o = GAME_VAR(uint32_t *, ADDR(CardArt_FullList));
            CALL_THIS(((uint32_t *)*o)[0x34 / 4], o, 1);
            GAME_VAR(uint32_t *, ADDR(CardArt_FullList)) = 0;
        }
        if (GAME_VAR(uint32_t *, ADDR(CardArt_MiniList)) != 0) {
            uint32_t *o = GAME_VAR(uint32_t *, ADDR(CardArt_MiniList));
            CALL_THIS(((uint32_t *)*o)[0x34 / 4], o, 1);
            GAME_VAR(uint32_t *, ADDR(CardArt_MiniList)) = 0;
        }
    }
    return CALL(ScreenObject_Destruct, self);
}
