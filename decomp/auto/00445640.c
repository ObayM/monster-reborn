#include "../types/match.h"

/* Picks the cards won after a duel, preferring ones the player does not own yet, and sets how long until they are shown. */
GAME_FN(0x445640, THISCALL, void, Prize_PickCards, (Prize *self)) {
    uint32_t owned_count, total_count;
    uint32_t picked[3];
    uint32_t new_flags[3];
    uint32_t any_new;
    uint32_t tries;
    int32_t attempt;
    int32_t percent_owned;
    int32_t i;
    uint32_t remaining;
    uint32_t entry;

    /* a slot that never got a card keeps whatever the caller left on the stack */
    picked[0] = ORIG_STACK(uint32_t, 0x28);
    picked[1] = ORIG_STACK(uint32_t, 0x2c);
    picked[2] = ORIG_STACK(uint32_t, 0x30);

    self->count = (CALL(Duel_IsMatch) != 0) ? 3 : 1;

    CALL(CardAlbum_CountCards, &owned_count, &total_count);

    percent_owned = (int32_t)(owned_count * 100u) / (int32_t)total_count;
    tries = 1u + (uint32_t)(percent_owned >= 80) + (uint32_t)(percent_owned >= 90);

    any_new = 0;
    attempt = 0;

    if ((int32_t)tries > 0) {
        do {
            i = 0;
            any_new = 0;
            if (self->count > 0) {
                while (i < self->count) {
                    if (total_count == 0) {
                        remaining = 0;
                    } else {
                        remaining = CALL(Random_Next, (void *)ADDR(Rand_Twister)) % total_count;
                    }
                    entry = 1;
                    for (;;) {
                        uint16_t entry_bits = (uint16_t)CALL(CardPack_GetEntry, entry);
                        uint16_t pack_mask = (uint16_t)CALL(CardPack_GetMask);
                        if ((uint16_t)(entry_bits & pack_mask) != 0) {
                            uint32_t before = remaining;
                            remaining = remaining - 1;
                            if (before == 0) {
                                picked[i] = entry;
                                break;
                            }
                        }
                        entry = entry + 1;
                        if ((int32_t)entry >= 0x45b)
                            break;
                    }
                    int32_t j = i - 1;
                    int32_t duplicate = 0;
                    while (j >= 0) {
                        if (picked[i] == picked[j]) {
                            duplicate = 1;
                            break;
                        }
                        j--;
                    }
                    /* the same slot is drawn again when the card is already picked */
                    if (duplicate)
                        continue;
                    uint8_t owned = GAME_VAR(uint8_t, ADDR(Trunk_Cards) + picked[i] * 2u);
                    new_flags[i] = (owned == 0) ? 1u : 0u;
                    any_new |= new_flags[i];
                    i = i + 1;
                }
                if (any_new != 0)
                    break;
            }
            attempt = attempt + 1;
        } while (attempt < (int32_t)tries);
    }

    for (i = 0; i < self->count; i = i + 1) {
        self->cards[i] = picked[i];
        self->is_new[i] = new_flags[i];
    }

    self->dry_count = Prize_DryCount;

    if (self->again != 0) {
        self->dry_count = 0;
        self->again = 0;
        return;
    }

    if (CALL(Duel_IsMatch) != 0) {
        uint32_t roll = CALL(Random_Next, (void *)ADDR(Rand_Twister));
        self->dry_count = self->dry_count + (roll & 7) + 3;
    } else {
        uint32_t roll = CALL(Random_Next, (void *)ADDR(Rand_Twister));
        self->dry_count = self->dry_count + (roll % 10) + 1;
    }

    if (self->dry_count >= 0x14) {
        if (any_new != 0) {
            self->dry_count = 0x11;
            self->again = 0;
        } else {
            self->dry_count = 0;
            self->again = 1;
        }
    } else {
        self->again = 0;
    }
}
