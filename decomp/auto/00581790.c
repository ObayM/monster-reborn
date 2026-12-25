#include "../types/duel.h"

/* Gust, Driving Snow and Major Riot: traps that answer when a card leaves a zone */
GAME_FN(0x581790, CDECLCALL, uint32_t, CanUse_WhenCardLost, (Effect *effect, Effect *cause, uint32_t part)) {
    if (part != 0) {
        return 0;
    }
    if ((effect->from & 0xfc0) != 0x700) {
        return 0;
    }
    uint32_t value = effect->value;
    uint32_t player = effect->player;
    if (((value >> 17) & 1) == player) {
        return 0;
    }
    if (((value >> 8) & 1) != player) {
        return 0;
    }
    uint32_t lost = CALL(Card_IdFromSerial, value & 0xff);
    uint32_t kind = CALL(Card_Kind, (lost & 0xffff0000u) | effect->id) & 0xffff;
    switch (kind) {
    case KIND_GUST:
        if ((value & 0x1e00) < 0xa00) {
            return 0;
        }
        if ((uint16_t)CALL(Card_Type, lost) == TYPE_TRAP) {
            return 0;
        }
        break;
    case KIND_DRIVING_SNOW:
        if ((value & 0x1e00) < 0xa00) {
            return 0;
        }
        if ((uint16_t)CALL(Card_Type, lost) != TYPE_TRAP) {
            return 0;
        }
        break;
    case KIND_MAJOR_RIOT:
        if ((value & 0x1e00) >= 0xa00) {
            return 0;
        }
        if (CALL(Card_IsMonster, lost) == 0) {
            return 0;
        }
        return (value & 0x3c0000) == 0x2c0000;
    default:
        return 0;
    }
    if (value & 0x400000) {
        return 0;
    }
    return (value & 0x3c0000) == 0x380000;
}
