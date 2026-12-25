#include "../decomp.h"

/* thunk: tail-calls a thiscall method on the global object at PictureFactory_Global */
GAME_FN(0x546310, CDECLCALL, uint32_t, PictureFactory_ConstructGlobal, (void)) {
    return CALL(PictureFactory_Construct, &PictureFactory_Global);
}
