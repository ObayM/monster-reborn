#include "../types/net.h"

/* One message more or fewer is still waiting for the other player's answer. */
GAME_FN(0x5bd0f0, CDECLCALL, uint32_t, Net_CountUnanswered, (uint32_t message, uint32_t add)) {
    uint32_t offset = message - NET_RESULT;
    if (offset > 0xa0) {
        return offset;
    }
    switch (message) {
    case NET_RESULT: case NET_RESULT_SEEN: case NET_EVENT: case NET_EVENT_DONE:
    case NET_ASK_TRIGGERED: case NET_NO_TRIGGERED: case NET_TRIGGERED:
    case NET_ASK_CHAIN: case NET_NO_CHAIN: case NET_CHAINED:
    case NET_SUMMON: case NET_SUMMON_DONE: case NET_RUN_EFFECT: case NET_EFFECT_DONE:
    case NET_ASK_TARGET: case NET_TARGET: case NET_ASK_COST: case NET_COST:
    case NET_QUESTION: case NET_ANSWER:
        if (add) {
            NET.unanswered++;
        } else {
            NET.unanswered--;
        }
        return NET.pending;
    default:
        return offset;
    }
}
