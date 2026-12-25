#include "../decomp.h"

/* stores a byte into the global at Display_EmulationOnly */
GAME_FN(0x4a8360, CDECLCALL, void, Display_SetEmulationOnly, (uint32_t emulation_only)) {
    Display_EmulationOnly = (uint8_t)emulation_only;
}
