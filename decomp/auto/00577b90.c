#include "../types/duel.h"

/* the Effect-shaped argument Field_SendCards takes, built on the stack */
typedef struct SendArgs {
    uint16_t id;        /* 0x00 */
    uint16_t from;      /* 0x02  Effect: who sends, in the lowest bit */
    uint32_t zeros[3];  /* 0x04  Effect.flags and Effect.targets, all zero here */
    uint32_t value;     /* 0x10 */
} SendArgs;

/* a fusion material goes to the graveyard */
GAME_FN(0x577b90, CDECLCALL, uint32_t, Place_UseAsMaterial, (uint32_t player, uint32_t place)) {
    SendArgs args;
    args.from = (uint16_t)(player & 1);
    uint32_t bit = 1u << ((player * 16 + place) & 31);
    args.id = 0;
    args.zeros[0] = 0;
    args.zeros[1] = 0;
    args.zeros[2] = 0;
    args.value = 0;
    return (CALL(Field_SendCards, &args, bit, PLACE_GRAVE, 0x20) & bit) != 0;
}
