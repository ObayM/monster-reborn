#include "../types/duel.h"

/* to the chain, or to the effects that wait to start one */
GAME_FN(0x5ba310, CDECLCALL, void, Chain_Add, (uint32_t on_chain, uint32_t packed, uint32_t serial, uint32_t value)) {
    if ((packed & 0xffff) == 0)
        return;

    /* over the network, when the turn player sits elsewhere, the move is reported instead of added here */
    uint8_t phase = Duel_Phase;
    if ((phase & 0x10) != 0 && ((((uint8_t)~Duel_Seats) ^ phase) & 1) == 0) {
        uint16_t message[6];
        message[0] = (uint16_t)on_chain;
        message[1] = (uint16_t)packed;
        message[2] = (uint16_t)(packed >> 16);
        message[3] = (uint16_t)value;
        message[4] = (uint16_t)(value >> 16);
        message[5] = (uint16_t)serial;
        CALL(Net_Send, 0xf072, message, 0xc);
        return;
    }

    Effect *effect;
    if (on_chain != 0)
        effect = &CHAIN[Chain_Count];
    else
        effect = &WAITING[Waiting_Count];
    CALL(MemZero, effect, sizeof(Effect));

    effect->id = (uint16_t)packed;

    /* packed: the card word in the low half, above it place, part, by_other, index and player */
    uint32_t fields = (((packed >> 24) & 1) << 2) | ((packed >> 21) & 3);
    fields = (fields << 6) | ((packed >> 25) & 0x3f);
    fields = (fields << 5) | ((packed >> 16) & 0x1f);

    /* from: player, place, index, part and by_other, from bit 0 up; the old top bit of the word is kept */
    uint32_t old_from = effect->from;
    uint32_t word = ((packed >> 31) ^ (old_from & 1)) & 1;
    word ^= old_from;
    word &= 0x8001;
    fields = (fields << 1) | word;
    effect->from = (uint16_t)fields;

    /* the serial number goes into the flags word, bits 5 to 12 */
    uint32_t flags = FIELD(uint16_t, effect, 4);
    flags = ((serial & 0xff) << 5) | (flags & 0xe01f);
    FIELD(uint16_t, effect, 4) = (uint16_t)flags;

    /* the value arrives as two 16-bit halves */
    FIELD(uint16_t, effect, 0x10) = (uint16_t)value;
    FIELD(uint16_t, effect, 0x12) = (uint16_t)(value >> 16);

    if (on_chain != 0)
        Chain_Count++;
    else
        Waiting_Count++;

    /* a card on the table that is used now counts as in use */
    uint16_t from = FIELD(uint16_t, effect, 2);
    if ((uint32_t)(from & 0x3e) <= 0x14 && (from & 0x3000) == 0)
        CALL(Place_ChangeFlag, from & 1, (from >> 1) & 0x1f, 1, 1);
}
