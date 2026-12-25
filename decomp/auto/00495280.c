#include "../decomp.h"

/* registers callback 0x4481f0 once */
GAME_FN(0x495280, CDECLCALL, uint32_t, RegisterCallback_495280, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
