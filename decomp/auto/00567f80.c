#include "../cards.h"

/* spells that change one player's life, hand or deck */
GAME_FN(0x567f80, CDECLCALL, uint32_t, Card_TargetsPlayer, (uint32_t id))
{
    switch (KIND(id)) {
    case KIND_MOOYAN_CURRY ... KIND_OOKAZI:
    case KIND_GRACEFUL_CHARITY:
    case KIND_MESMERIC_CONTROL:
    case KIND_BLUE_MEDICINE:
    case KIND_RAIMEI:
    case KIND_POT_OF_GREED:
    case KIND_THE_INEXPERIENCED_SPY:
    case KIND_THE_CHEERFUL_COFFIN:
    case KIND_RESTRUCTER_REVOLUTION:
    case KIND_CONFISCATION:
    case KIND_DELINQUENT_DUO:
    case KIND_THE_FORCEFUL_SENTRY:
        return 1;
    }
    return 0;
}
