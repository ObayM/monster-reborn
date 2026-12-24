#include "../decomp.h"

/* Initializes an array of count RefNodes, each 0x10 bytes, from src */
typedef struct RefNode {
    uint8_t opaque[0x10];
} RefNode;
_Static_assert(sizeof(RefNode) == 0x10, "RefNode");

GAME_FN(0x544380, STDCALL, void, RefNode_InitArray_544380, (RefNode *self, uint32_t count, RefNode *src)) {
    while (count != 0) {
        CALL_CDECL(0x544510, self, src);
        self++;
        count--;
    }
}
