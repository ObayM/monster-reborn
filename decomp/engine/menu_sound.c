/* Menu sounds */
#include "../decomp.h"

/* plays the sound that goes with a menu command id */
GAME_FN(0x44ef40, CDECLCALL, void, Sound_PlayMenu, (uint32_t id)) {
    switch (id) {
    case 6:
        CALL(Sound_Play, 0x10000010, 0);
        break;
    case 7:
        CALL(Sound_Play, 0x1000000f, 0);
        break;
    case 9:
        CALL(Sound_Play, 0x10000009, 0);
        break;
    case 0x19:
        CALL(Sound_Play, 0x1000000a, 0);
        break;
    }
}
