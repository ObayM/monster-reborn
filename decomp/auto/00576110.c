#include "../types/events.h"

/* packs the byte-sized arguments into the three event arguments */
GAME_FN(0x576110, CDECLCALL, uint32_t, Event_PutOnField,
        (uint32_t player, uint32_t place, uint32_t index, uint32_t card_owner, uint32_t card_copy,
         uint32_t face_up, uint32_t defense)) {
    uint32_t from = (player & 1) | (place & 0x7f) << 1 | (index & 0xff) << 8;
    uint32_t serial = (card_copy & 0x7f) << 1 | (card_owner & 1);
    uint32_t how = (defense & 0xff) << 8 | (face_up & 0xff);
    return CALL(Event_Post, EVENT_PUT_ON_FIELD, from, serial, how);
}
