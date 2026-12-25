#include "../decomp.h"

/* moves the exchange of decks and random seed one step along, 1 when there's nothing left to do */
GAME_FN(0x5bdb40, CDECLCALL, uint32_t, Net_ExchangeDecks, (void)) {
    uint32_t pending;

    if (CALL(Net_Receive) == 0)
        return 1;

    switch (Pending_Questions & 7) {
    case 0:
        CALL(Net_SendDeck);
        pending = Pending_Questions;
        Pending_Questions = pending ^ (((pending + 1) ^ pending) & 7);
        return 0;
    case 1:
        if ((Pending_Questions & 8) == 0)
            return 0;
        pending = Pending_Questions;
        Pending_Questions = pending ^ (((pending + 1) ^ pending) & 7);
        return 0;
    case 2:
        if (CALL(NetPeer_AmHost) != 0) {
            CALL(Net_SendSeed);
        } else if ((Pending_Questions & 0x10) == 0) {
            return 0;
        }
        pending = Pending_Questions;
        Pending_Questions = pending ^ (((pending + 1) ^ pending) & 7);
        return 0;
    default:
        return 1;
    }
}
