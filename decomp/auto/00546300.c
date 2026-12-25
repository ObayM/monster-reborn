#include "../decomp.h"

/* Calls a helper and then tail-calls the next routine. */
GAME_FN(0x546300, CDECLCALL, uint32_t, PictureFactory_StaticInit, (void)) {
    CALL(PictureFactory_ConstructGlobal);
    return CALL(PictureFactory_AtExit);
}
