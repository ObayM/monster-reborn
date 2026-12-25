#include "../decomp.h"

/* registers the callback at PictureFactory_StaticDestruct with the loader/initializer at Exit_Register */
GAME_FN(0x546320, CDECLCALL, uint32_t, PictureFactory_AtExit, (void)) {
    return CALL(Exit_Register, AT_PictureFactory_StaticDestruct);
}
