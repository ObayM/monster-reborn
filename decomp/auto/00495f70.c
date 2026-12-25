#include "../decomp.h"

/* lookup in a tree-like container: writes found node (or end node this->4) into *out */
GAME_FN(0x495f70, THISCALL, uint32_t, Tree_LowerBoundCheck, (uint32_t this_, uint32_t *out, uint32_t *key)) {
    uint32_t node = CALL(Map_LowerBound_496350, this_, key);
    uint32_t end = FIELD(uint32_t, this_, 4);
    if (node != end && *key >= FIELD(uint32_t, node, 0xc)) {
        *out = node;
        return (uint32_t)out;
    }
    *out = end;
    return (uint32_t)out;
}
