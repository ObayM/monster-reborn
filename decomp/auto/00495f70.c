#include "../decomp.h"

/* lookup in a tree-like container: writes the found node, or the end node this->4, into *out */
GAME_FN(0x495f70, THISCALL, uint32_t, ComMap_Find, (uint32_t map, uint32_t *out, uint32_t *key)) {
    uint32_t node = CALL(ComMap_LowerBound, map, key);
    uint32_t end = FIELD(uint32_t, map, 4);

    if (node != end && *key >= FIELD(uint32_t, node, 0xc)) {
        *out = node;
        return (uint32_t)out;
    }
    *out = end;
    return (uint32_t)out;
}
