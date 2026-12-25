#include "../decomp.h"

/* checks whether the type of thrown matches the one caught, honouring their flags and the required qualifiers */
GAME_FN(0x5c67dc, CDECLCALL, uint32_t, Exception_TypeMatches, (const uint8_t *thrown, const uint8_t *caught,
                                                   const uint8_t *required)) {
    uint8_t *thrown_type = FIELD(uint8_t *, thrown, 4);
    if (thrown_type == NULL || thrown_type[8] == 0)
        return 1;

    uint8_t *caught_type = FIELD(uint8_t *, caught, 4);
    if (thrown_type != caught_type && CALL(Crt_StrCmp, thrown_type + 8, caught_type + 8) != 0)
        return 0;

    if ((caught[0] & 2) && !(thrown[0] & 8))
        return 0;

    uint8_t mask = *required;
    if ((mask & 1) && !(thrown[0] & 1))
        return 0;
    if ((mask & 2) && !(thrown[0] & 2))
        return 0;

    return 1;
}
