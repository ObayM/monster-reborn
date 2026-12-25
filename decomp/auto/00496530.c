#include "../decomp.h"

/* sets a one-time initialization bit and invokes a registration routine */
GAME_FN(0x496530, CDECLCALL, uint32_t, Processor_StaticInit1, (void)) {
    if (!(StaticInit_Guard & 1))
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
