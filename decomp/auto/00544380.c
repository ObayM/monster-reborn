#include "../decomp.h"

/* fills count consecutive RefNodes with copies of src */
typedef struct RefNode {
    uint8_t opaque[0x10];
} RefNode;
_Static_assert(sizeof(RefNode) == 0x10, "RefNode");

GAME_FN(0x544380, STDCALL, void, SharedRef_ConstructArchives, (RefNode *self, uint32_t count, RefNode *src))
{
    for (uint32_t i = 0; i < count; i++)
        CALL(SharedRef_CopyArchive, self + i, src);
}
