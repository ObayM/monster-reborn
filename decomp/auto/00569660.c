#include "../decomp.h"

/* 1 to 14, which terrain a field spell makes */
GAME_FN(0x569660, CDECLCALL, uint32_t, Terrain_FromKind, (uint32_t id)) {
    uint32_t kind = id & 0xffff;
    if (kind <= 0x42d) {
        if (kind == 0x42d) {
            return 7;
        }
        kind -= 0x149;
        if (kind <= 5) {
            return kind + 1;
        }
        return kind & 0xffff0000;
    }
    if (kind <= 0x60b) {
        if (kind == 0x60b) {
            return 0xe;
        }
        kind -= 0x465;
        if (kind <= 5) {
            return kind + 8;
        }
        return kind & 0xffff0000;
    }
    return 0;
}
