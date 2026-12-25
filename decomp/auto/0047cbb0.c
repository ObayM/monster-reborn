#include "../decomp.h"

/* marks the static initialization done and registers an empty exit callback */
GAME_FN(0x47cbb0, CDECLCALL, uint32_t, AlbumCardInfo_StaticInit, (void))
{
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
