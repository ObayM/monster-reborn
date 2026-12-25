#include "../decomp.h"

/* dispatches a tagged 16-bit command through the object table; tag 0x16 runs the special list-cleanup path */
typedef struct CmdRefNode CmdRefNode;
struct CmdRefNode {
    uint32_t *vtbl;       /* 0x00 */
    uint32_t obj;         /* 0x04 */
    CmdRefNode *next;     /* 0x08 */
    CmdRefNode *prev;     /* 0x0c */
};
_Static_assert(offsetof(CmdRefNode, vtbl) == 0, "CmdRefNode.vtbl");
_Static_assert(offsetof(CmdRefNode, obj) == 4, "CmdRefNode.obj");
_Static_assert(offsetof(CmdRefNode, next) == 8, "CmdRefNode.next");
_Static_assert(offsetof(CmdRefNode, prev) == 0xc, "CmdRefNode.prev");

/* each side takes 0x46 sixteen-byte nodes: node 0 is the hand vector, nodes 1 to 0x15 the table refs,
 * the rest the piles. The spot word's bits 1 to 5 name a place, so the tag is the place doubled and
 * 0xb (the hand) shows up as 0x16; bits 6 to 13 are the index within the place */
GAME_FN(0x41d3f0, THISCALL, uint32_t, CardViews_Remove, (uint8_t *self, uint16_t *command))
{
    uint32_t word = *(volatile uint16_t *)command;
    uint32_t tag = word & 0x3e;
    CmdRefNode *nodes = (CmdRefNode *)self;

    if (tag == 0x16) {  /* the hand: erase one ref from the vector, the later ones stepping into its ring slot */
        CmdRefNode *side = nodes + (word & 1) * 0x46;
        CmdRefNode *first = *(CmdRefNode **)((uint8_t *)side + 4);
        CmdRefNode *last = *(CmdRefNode **)((uint8_t *)side + 8);
        CmdRefNode *hole = first + ((word >> 6) & 0xff);

        if (hole + 1 != last) {
            CmdRefNode *dest = hole;
            for (;;) {
                CmdRefNode *src = dest + 1;
                CALL_THIS(dest->vtbl[1], dest);
                if (src->next != NULL) {
                    dest->next = src;
                    dest->prev = src->prev;
                    src->prev->next = dest;
                    src->prev = dest;
                }
                dest->obj = src->obj;
                dest += 1;
                if (dest + 1 == last)
                    break;
            }
        }

        last = *(CmdRefNode **)((uint8_t *)side + 8);
        {
            CmdRefNode *spare = last - 1;
            if (spare != last) {
                do {
                    CALL_THIS(spare->vtbl[0], spare, 0);
                    spare += 1;
                } while (spare != last);
            }
        }
        {
            CmdRefNode *new_last = *(CmdRefNode **)((uint8_t *)side + 8);
            *(CmdRefNode **)((uint8_t *)side + 8) = new_last - 1;
        }

        word = *(volatile uint16_t *)command;
        CALL(Hand_RemoveCardPos, word & 1, (word >> 6) & 0xff);
        return CALL(CardViews_RenumberHands, self);
    }

    /* index 0x10 and up at a place below 5: the second table row, which starts at table[0x10] */
    if (tag < 0xa && (word & 0x3fc0) >= 0x400) {
        uint32_t node_index = ((word >> 1) & 0x1f) + 0x11 + (word & 1) * 0x46;
        CmdRefNode *node = nodes + node_index;
        return CALL_THIS(node->vtbl[1], node);
    }

    {   /* the table refs start one node after the hand vector; places below 10 hold several
         * cards, so the index adds on, the rest name their ref by the place alone */
        uint32_t node_index;
        if (tag < 0x14)
            node_index = ((word >> 6) & 0xff) + ((word >> 1) & 0x1f);
        else
            node_index = (word >> 1) & 0x1f;
        CmdRefNode *node = nodes + node_index + (word & 1) * 0x46 + 1;
        return CALL_THIS(node->vtbl[1], node);
    }
}
