#include "../decomp.h"

/* one node of the map's red-black tree, as four-byte slots:
 * 0 left, 1 parent, 2 right, 5 color (0 = red, 1 = black) */
typedef uint32_t *MapNode;
#define MAPNIL ((MapNode)ComMap_Nil)

/* rotate the subtree at x one step to the left, under the map's critical section */
static void Map_Lrot(MapNode head, MapNode x) {
    uint32_t lk;
    MapNode y;
    CALL(CritSec_Enter, &lk);
    y = (MapNode)x[2];
    x[2] = y[0];
    if ((MapNode)y[0] != MAPNIL) ((MapNode)y[0])[1] = (uint32_t)x;
    y[1] = x[1];
    if (x == (MapNode)head[1]) head[1] = (uint32_t)y;
    else if (x == (MapNode)((MapNode)x[1])[0]) ((MapNode)x[1])[0] = (uint32_t)y;
    else ((MapNode)x[1])[2] = (uint32_t)y;
    y[0] = (uint32_t)x;
    x[1] = (uint32_t)y;
    CALL_THIS(AT_CritSec_Leave, &lk);
}

/* the same one step to the right */
static void Map_Rrot(MapNode head, MapNode x) {
    uint32_t lk;
    MapNode y;
    CALL(CritSec_Enter, &lk);
    y = (MapNode)x[0];
    x[0] = y[2];
    if ((MapNode)y[2] != MAPNIL) ((MapNode)y[2])[1] = (uint32_t)x;
    y[1] = x[1];
    if (x == (MapNode)head[1]) head[1] = (uint32_t)y;
    else if (x == (MapNode)((MapNode)x[1])[2]) ((MapNode)x[1])[2] = (uint32_t)y;
    else ((MapNode)x[1])[0] = (uint32_t)y;
    y[2] = (uint32_t)x;
    x[1] = (uint32_t)y;
    CALL_THIS(AT_CritSec_Leave, &lk);
}

/* red-black tree map erase(iterator): unlinks node, rebalances, frees it, returns next iterator via out.
 * x, y, z as in the classic algorithm: z is the node freed, x the child that takes its place,
 * y the successor spliced into z's position (and the sibling while repairing the colors) */
GAME_FN(0x495920, THISCALL, uint32_t *, ComMap_Erase, (uint32_t *self, uint32_t *out, uint32_t it)) {
    uint32_t lk0, lk1;
    MapNode z = (MapNode)it;
    MapNode head = (MapNode)self[1];
    MapNode x, y = 0;
    int both = 0;

    CALL(ComMap_NextNode, &it);
    CALL(CritSec_Enter, &lk0);

    if ((MapNode)z[0] == MAPNIL) {
        x = (MapNode)z[2];
    } else if ((MapNode)z[2] == MAPNIL) {
        x = (MapNode)z[0];
    } else {
        y = (MapNode)z[2];
        CALL(CritSec_Enter, &lk1);
        while ((MapNode)y[0] != MAPNIL) y = (MapNode)y[0];
        CALL_THIS(AT_CritSec_Leave, &lk1);
        x = (MapNode)y[2];
        both = 1;
    }

    if (both && y != z) {
        uint32_t color;
        ((MapNode)z[0])[1] = (uint32_t)y;
        y[0] = z[0];
        if (y == (MapNode)z[2]) {
            x[1] = (uint32_t)y;
        } else {
            x[1] = y[1];
            ((MapNode)y[1])[0] = (uint32_t)x;
            y[2] = z[2];
            ((MapNode)z[2])[1] = (uint32_t)y;
        }
        if ((MapNode)head[1] == z) {
            head[1] = (uint32_t)y;
        } else {
            MapNode parent = (MapNode)z[1];
            if ((MapNode)parent[0] == z) parent[0] = (uint32_t)y;
            else parent[2] = (uint32_t)y;
        }
        y[1] = z[1];
        color = y[5]; y[5] = z[5]; z[5] = color;
    } else {
        x[1] = z[1];
        if ((MapNode)head[1] == z) {
            head[1] = (uint32_t)x;
        } else {
            MapNode parent = (MapNode)z[1];
            if ((MapNode)parent[0] == z) parent[0] = (uint32_t)x;
            else parent[2] = (uint32_t)x;
        }
        if ((MapNode)head[0] == z) {
            if ((MapNode)z[2] == MAPNIL) {
                head[0] = z[1];
            } else {
                MapNode leftmost = x;
                CALL(CritSec_Enter, &lk1);
                while ((MapNode)leftmost[0] != MAPNIL) leftmost = (MapNode)leftmost[0];
                CALL_THIS(AT_CritSec_Leave, &lk1);
                head[0] = (uint32_t)leftmost;
            }
        }
        if ((MapNode)head[2] == z) {
            if ((MapNode)z[0] == MAPNIL) {
                head[2] = z[1];
            } else {
                MapNode rightmost = x;
                CALL(CritSec_Enter, &lk1);
                while ((MapNode)rightmost[2] != MAPNIL) rightmost = (MapNode)rightmost[2];
                CALL_THIS(AT_CritSec_Leave, &lk1);
                head[2] = (uint32_t)rightmost;
            }
        }
    }

    /* z was black: repairing now, since a missing black node breaks the balance */
    if (z[5] == 1) {
        while (x != (MapNode)head[1] && x[5] == 1) {
            MapNode parent = (MapNode)x[1];
            if (x == (MapNode)parent[0]) {
                y = (MapNode)parent[2];
                if (y[5] == 0) {
                    y[5] = 1;
                    ((MapNode)x[1])[5] = 0;
                    Map_Lrot(head, (MapNode)x[1]);
                    y = (MapNode)((MapNode)x[1])[2];
                }
                if (((MapNode)y[0])[5] == 1 && ((MapNode)y[2])[5] == 1) {
                    y[5] = 0;
                    x = (MapNode)x[1];
                } else {
                    if (((MapNode)y[2])[5] == 1) {
                        ((MapNode)y[0])[5] = 1;
                        y[5] = 0;
                        Map_Rrot(head, y);
                        y = (MapNode)((MapNode)x[1])[2];
                    }
                    y[5] = ((MapNode)x[1])[5];
                    ((MapNode)x[1])[5] = 1;
                    ((MapNode)y[2])[5] = 1;
                    Map_Lrot(head, (MapNode)x[1]);
                    break;
                }
            } else {
                y = (MapNode)parent[0];
                if (y[5] == 0) {
                    y[5] = 1;
                    ((MapNode)x[1])[5] = 0;
                    Map_Rrot(head, (MapNode)x[1]);
                    y = (MapNode)((MapNode)x[1])[0];
                }
                if (((MapNode)y[2])[5] == 1 && ((MapNode)y[0])[5] == 1) {
                    y[5] = 0;
                    x = (MapNode)x[1];
                } else {
                    if (((MapNode)y[0])[5] == 1) {
                        ((MapNode)y[2])[5] = 1;
                        y[5] = 0;
                        Map_Lrot(head, y);
                        y = (MapNode)((MapNode)x[1])[0];
                    }
                    y[5] = ((MapNode)x[1])[5];
                    ((MapNode)x[1])[5] = 1;
                    ((MapNode)y[0])[5] = 1;
                    Map_Rrot(head, (MapNode)x[1]);
                    break;
                }
            }
        }
        x[5] = 1;
    }

    CALL(Mem_Free, z);
    self[3] = self[3] - 1;
    *out = it;
    CALL_THIS(AT_CritSec_Leave, &lk0);
    return out;
}
