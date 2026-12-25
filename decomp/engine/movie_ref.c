/* Movie front end and silent stand-in */
#include "../types/movie.h"

GAME_EMPTY_INIT(0x54b740, MovieRef_StaticInit1)

/* constructor: clears owns and player, then sets the vtable and creates the player */
GAME_FN(0x54b770, THISCALL, void *, MovieRef_Construct, (MovieRef *self)) {
    self->owns = 0;
    self->player = NULL;
    self->vtbl = ADDR(MovieRef_Vtable);
    CALL(MovieRef_CreatePlayer, self);
    return self;
}

/* destructor: only restores the base vtable */
GAME_FN(0x54b7c0, THISCALL, void, MovieBase_Destruct, (void *self)) {
    *(uint32_t *)self = ADDR(MovieBase_Vtable);
}

/* tail-jumps to the player's Pause method */
GAME_FN(0x54b7d0, THISCALL, uint32_t, MovieRef_Pause, (MovieRef *self)) {
    void *player = self->player;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, player, 0), MOVIE_PAUSE);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, player);
}

/* forwards one stack argument to the player's mode setter */
GAME_FN(0x54b7e0, THISCALL, uint32_t, MovieRef_SetModeByte, (MovieRef *self, uint32_t mode)) {
    void *player = self->player;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, player, 0), 0x24);
    return CALL_THIS(fn, player, mode);
}

/* tail-jumps to the player's GetPosition method */
GAME_FN(0x54b7f0, THISCALL, uint32_t, MovieRef_GetPosition, (MovieRef *self)) {
    void *player = self->player;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, player, 0), MOVIE_GET_POSITION);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, player);
}

/* forwards the seek position to the player */
GAME_FN(0x54b800, THISCALL, uint32_t, MovieRef_Seek, (MovieRef *self, uint32_t position)) {
    return VCALL(self->player, MOVIE_SEEK, position);
}

/* forwards the volume to the player */
GAME_FN(0x54b810, THISCALL, uint32_t, MovieRef_SetVolume, (MovieRef *self, uint32_t volume)) {
    return VCALL(self->player, MOVIE_SET_VOLUME, volume);
}

/* tail-jumps to the player's GetVolume method */
GAME_FN(0x54b820, THISCALL, uint32_t, MovieRef_GetVolume, (MovieRef *self)) {
    void *player = self->player;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, player, 0), MOVIE_GET_VOLUME);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, player);
}

/* forwards both arguments to the player's GetDuration method */
GAME_FN(0x54b830, THISCALL, uint32_t, MovieRef_GetDuration, (MovieRef *self, uint32_t a, uint32_t b)) {
    return VCALL(self->player, MOVIE_GET_DURATION, a, b);
}

/* reads the player's field 0x12e through an unnamed virtual slot */
GAME_FN(0x54b840, THISCALL, uint32_t, MovieRef_GetField12E, (MovieRef *self)) {
    void *player = self->player;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, player, 0), 0x58);
    return CALL_THIS(fn, player);
}

/* forwards both arguments to the player's SetPosition method */
GAME_FN(0x54b850, THISCALL, uint32_t, MovieRef_SetPosition, (MovieRef *self, uint32_t a, uint32_t b)) {
    return VCALL(self->player, MOVIE_SET_POSITION, a, b);
}

/* tail-calls the player's draw-position method, forwarding EDX and one stack argument */
GAME_FN(0x54b870, FASTCALL, uint32_t, MovieRef_GetDrawPos, (MovieRef *self, uint32_t edx_arg, uint32_t stack_arg)) {
    void *player = self->player;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, player, 0), 0x48);
    return CALL_FAST(fn, player, edx_arg, stack_arg);
}

/* tail-jumps to the movie's virtual method at vtable slot 0x5c */
GAME_FN(0x54b880, THISCALL, uint32_t, MovieRef_GetCenterFlag, (MovieRef *self)) {
    void *player = self->player;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, player, 0), 0x5c);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, player);
}

/* tail-forwards to the movie's Movie_IsOpen, keeping the caller's EDX */
GAME_FN(0x54b890, FASTCALL, uint32_t, MovieRef_IsOpen, (MovieRef *self, uint32_t edx)) {
    uint32_t *vtbl = *(uint32_t **)self->player;
    return CALL_FAST(vtbl[MOVIE_IS_OPEN / 4], self->player, edx);
}

/* forwards to the movie's Movie_HasAudio */
GAME_FN(0x54b8a0, THISCALL, uint32_t, MovieRef_HasAudio, (MovieRef *self)) {
    return VCALL(self->player, MOVIE_HAS_AUDIO);
}

/* forwards four arguments to the movie's frame update, vtable slot 0x4c */
GAME_FN(0x54b8b0, THISCALL, uint32_t, MovieRef_UpdateFrame,
        (MovieRef *self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)) {
    return VCALL(self->player, 0x4c, a0, a1, a2, a3);
}

/* forwards to the movie's frame surface, vtable slot 0x50 */
GAME_FN(0x54b8c0, THISCALL, uint32_t, MovieRef_GetFrameSurface, (MovieRef *self, uint32_t arg)) {
    return VCALL(self->player, 0x50, arg);
}

/* forwards three arguments to Movie_SetSize */
GAME_FN(0x54b8d0, THISCALL, uint32_t, MovieRef_SetSize,
        (MovieRef *self, uint32_t a, uint32_t b, uint32_t c)) {
    return VCALL(self->player, MOVIE_SET_SIZE, a, b, c);
}

GAME_DELETE(0x54b8f0, MovieRef_Delete, MovieRef_Destruct)

/* destructor: switches to the class vtable, releases the owned player, then restores the base vtable */
GAME_FN(0x54b910, THISCALL, void, MovieRef_Destruct, (MovieRef *self)) {
    self->vtbl = ADDR(MovieRef_Vtable);
    if (self->owns && self->player) {
        VCALL(self->player, 0x00, 1);
    }
    self->vtbl = ADDR(MovieBase_Vtable);
}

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

/* sets the mode byte and reports success */
GAME_FN(0x54bab0, THISCALL, uint32_t, NoMovie_SetModeByte, (void *self, uint8_t mode)) {
    FIELD(uint8_t, self, 4) = mode;
    return 0;
}

/* always refuses */
GAME_FN(0x54bac0, THISCALL, uint32_t, NoMovie_Refuse, (uint8_t *self, uint32_t))
{
    return 0xffffffff;
}

/* a fixed, very low volume */
GAME_FN(0x54bad0, CDECLCALL, uint32_t, NoMovie_GetVolume, (void)) {
    return 0xffffd8f0;
}

/* always fails */
GAME_FN(0x54bae0, CDECLCALL, uint32_t, NoMovie_Fail, (void))
{
    return 0xffffffff;
}

GAME_DELETE(0x54baf0, NoMovie_Delete, MovieBase_Destruct)
GAME_EMPTY_INIT(0x54bb10, MovieRef_StaticInit2)
GAME_EMPTY_INIT(0x54bb40, MovieRef_StaticInit3)
GAME_EMPTY_INIT(0x54bb70, MovieRef_StaticInit4)

/* one-time init flag, then registers Static_DoNothing with the exit list */
GAME_FN(0x54bba0, THISCALL, uint32_t, MovieRef_StaticInit5, (void *self)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
