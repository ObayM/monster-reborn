#include "../types/movie.h"

/* the silent stand-in player: just a vtable and an empty owns flag */
typedef struct NoMovie {
    uint32_t vtbl;  /* 0x00 */
    uint8_t owns;   /* 0x04 */
} NoMovie;

static NoMovie *NoMovie_Create(void) {
    NoMovie *player = (NoMovie *)CALL(Mem_Alloc, sizeof(NoMovie));
    if (!player) return NULL;
    player->vtbl = ADDR(NoMovie_Vtable);
    player->owns = 0;
    return player;
}

static void Player_Delete(MovieRef *player) {
    if (player) VCALL(player, MOVIE_DELETE, 1);
}

/* lets go of the player the slot holds, if any */
static void ReleaseHeldPlayer(MovieRef *slot) {
    if (slot->owns == 0) {
        slot->owns = 0;
        slot->player = 0;
        return;
    }
    Player_Delete((MovieRef *)CALL(OwnedPtr_Detach, &slot->owns));
}

/* A DirectShow movie, or the silent stand-in. */
GAME_FN(0x54b970, CDECLCALL, void, MovieRef_CreatePlayer, (MovieRef *slot)) {
    if (Movie_Backend == 0) {
        MovieRef *player = (MovieRef *)NoMovie_Create();
        ReleaseHeldPlayer(slot);
        if (player) {
            slot->player = player;
            slot->owns = 1;
        }
        return;
    }

    if (Movie_Backend != 1) return;

    Movie *mem = (Movie *)CALL(Mem_Alloc, sizeof(Movie));
    MovieRef *player = mem ? (MovieRef *)CALL(Movie_Construct, mem) : NULL;
    ReleaseHeldPlayer(slot);
    if (player) {
        slot->player = player;
        slot->owns = 1;
    }
    if (Movie_HasDirectShow) return;

    /* no DirectShow after all: swap the real player for the stand-in */
    player = (MovieRef *)NoMovie_Create();
    uint8_t had = slot->owns;
    MovieRef *old = slot->player;
    slot->owns = 0;
    slot->player = 0;
    if (had) Player_Delete(old);
    if (player) {
        slot->player = player;
        slot->owns = 1;
    }
}
