/* The duel screen object and its parts */
#include "../types/chain_mark.h"
#include "../types/duel.h"
#include "../types/duel_field.h"
#include "../types/game.h"
#include "../types/keys.h"
#include "../types/life_display.h"
#include "../types/phase_buttons.h"
#include "../pictures.h"
#include "../types/place_marks.h"
#include "../types/scene_stack.h"

/* thin wrapper: tail-calls a thiscall method on the duel screen */
GAME_FN(0x44ba00, CDECLCALL, uint32_t, DuelField_UpdateMusic, (void)) {
    return CALL_THIS(AT_DuelField_PlayMusic, (uint32_t)DuelField_Instance);
}

/* True if any overlay on the duel screen says so. */
GAME_FN(0x44ba10, CDECLCALL, uint32_t, DuelField_IsBusy, (void)) {
    uint32_t base = (uint32_t)DuelField_Instance;
    uint32_t cur = *(uint32_t *)(base + 0x132c);

    while (cur != *(uint32_t *)(base + 0x1330)) {
        uint32_t obj = *(uint32_t *)(cur + 4);
        uint32_t vtbl = *(uint32_t *)obj;
        if ((CALL_THIS(*(uint32_t *)(vtbl + 4), obj) & 0xff) != 0) {
            return 1;
        }
        cur += 0x10;
    }
    return 0;
}

/* stores a value into the duel screen's draw_mask field */
GAME_FN(0x44ba70, CDECLCALL, void, DuelField_SetDrawMask, (uint32_t value)) {
    FIELD(uint32_t, DuelField_Instance, 0x1314) = value;
}

/* clears the count of frames the cursor has been resting still */
GAME_FN(0x44ba90, CDECLCALL, void, DuelField_ResetHover, (void)) {
    FIELD(uint32_t, DuelField_Instance, 0x1320) = 0;
}

/* forwards one argument to a thiscall method on a global object at DuelField_Instance + 0x1328 */
GAME_FN(0x44bad0, CDECLCALL, uint32_t, DuelField_AddOverlay, (uint32_t param))
{
    return CALL(Vector_PushSharedRef, (uint32_t)((uint8_t *)DuelField_Instance + 0x1328), param);
}

/* Picks the music by mode and the life point difference. */
GAME_FN(0x44c320, CDECLCALL, uint32_t, DuelField_PlayMusic, (void)) {
    uint32_t shown_player = Duel_Seats & 1;
    uint32_t other_player = (~Duel_Seats) & 1;
    int32_t other_life = (int32_t)(uint32_t)GAME_VAR(uint16_t, ADDR(Player_LifePoints) + other_player * 0xd44);
    int32_t shown_life = (int32_t)(uint32_t)GAME_VAR(uint16_t, ADDR(Player_LifePoints) + shown_player * 0xd44);
    int32_t diff = other_life - shown_life;

    if (diff >= 3000) {
        return CALL(Sound_Play, 0x20000008, 0xf);
    }
    if (diff <= -3000) {
        return CALL(Sound_Play, 0x20000007, 0xf);
    }
    switch (Duel_Mode) {
    case 3:
        return CALL(Sound_Play, 0x20000006, 0xf);
    case 1:
        return CALL(Sound_Play, 0x20000005, 0xf);
    default:
        return CALL(Sound_Play, 0x20000004, 0xf);
    }
}

/* the transition object embedded in the duel screen, only the fields the constructor touches */
struct DuelTransitionInit {
    uint32_t vtbl;              /* 0x00 */
    uint8_t unknown_04;         /* 0x04 */
    uint8_t unknown_05;         /* 0x05 */
    uint16_t unknown_06;        /* 0x06 */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t unknown_0c;        /* 0x0c */
    uint32_t unknown_10;        /* 0x10  0x20 */
    uint32_t unknown_14;        /* 0x14 */
    uint32_t unknown_18;        /* 0x18 */
    uint32_t unknown_1c;        /* 0x1c */
    uint32_t unknown_20;        /* 0x20 */
    uint32_t unknown_24;        /* 0x24 */
};

/* Constructs the duel screen, initialising every embedded sub-object and registering it in globals */
GAME_FN(0x44c3e0, THISCALL, uint8_t *, DuelField_Construct, (DuelField *self)) {
    self->unknown_08[0] = 0;
    self->game = 0;
    self->vtbl = ADDR(Screen_Vtable);

    struct DuelTransitionInit *transition = (struct DuelTransitionInit *)self->transition;
    transition->unknown_04 = 0;
    transition->unknown_05 = 0;
    transition->unknown_0c = 0;
    transition->unknown_10 = 0x20;
    transition->unknown_24 = 0;
    transition->vtbl = ADDR(DuelTransition_Vtable);
    DuelTransition_Instance = (uint32_t)transition;
    transition->unknown_18 = 0;
    transition->unknown_14 = 0;
    transition->unknown_20 = 0;
    transition->unknown_1c = 0;

    CALL(DuelDetail_Construct, self->card_panel);
    CALL(FieldView_Construct, &self->field);

    uint8_t *cards = (uint8_t *)&self->cards;
    CALL(Array_ConstructEach, cards, 0x460, 2, AT_SideViews_Construct, AT_SideViews_Destruct);
    CALL(AffectMarks_Construct, cards + 0x8c0);
    Duel_CardViews = (uint32_t)cards;
    CALL(Pile_SetPlace, cards + 0x160, 0, 0xd, 0);
    CALL(Pile_SetPlace, cards + 0x220, 0, 0xc, 0);
    CALL(Pile_SetPlace, cards + 0x2e0, 0, 0xe, 0);
    CALL(Pile_SetPlace, cards + 0x3a0, 0, 0xf, 0);
    CALL(Pile_SetPlace, cards + 0x5c0, 1, 0xd, 0);
    CALL(Pile_SetPlace, cards + 0x680, 1, 0xc, 0);
    CALL(Pile_SetPlace, cards + 0x740, 1, 0xe, 0);
    CALL(Pile_SetPlace, cards + 0x800, 1, 0xf, 0);

    uint8_t *life = (uint8_t *)self->life;
    CALL(Array_ConstructEach, life, 0x40, 2, AT_LifeDisplay_Construct, AT_LifeDisplay_Destruct);
    uint8_t *life_pictures = life + 0x80;
    CALL(Layout_Construct, life_pictures);
    CALL(Layout_Construct, life + 0x10c);
    CALL(ImageList_LoadGameFile, life_pictures, STR(0x5ebcb4, "duel/life/lifepoint.txt"));
    CALL(ImageList_LoadGameFile, life + 0x10c, STR(0x5ebca0, "duel/life/match.txt"));
    /* both displays point back at the pair's base and each knows its player index */
    FIELD(uint32_t, life, 0x20) = 0;
    FIELD(uint32_t, life, 0x10) = (uint32_t)life;
    FIELD(uint32_t, life, 0x60) = 1;
    FIELD(uint32_t, life, 0x50) = (uint32_t)life;

    self->pointer[0] = ADDR(DuelPointer_Vtable);
    Duel_Pointer = (uint32_t)self->pointer;
    CALL(PhaseButtons_Construct, self->phase_bar, 0);
    CALL(AttackDisplay_Construct, self->attack);
    CALL(HelpTip_Construct, self->help);
    CALL(ObjectList_Construct, self->place_marks);
    FIELD(uint32_t, self->place_marks, 0x0) = ADDR(PlaceMarks_Vtable);
    PlaceMarks_Instance = (PlaceMarks *)self->place_marks;
    CALL(ObjectList_Construct, self->chain_marks);
    FIELD(uint32_t, self->chain_marks, 0x0) = ADDR(ChainMarks_Vtable);
    ChainMarks_Instance = (ChainMarks *)self->chain_marks;

    CALL(Duel_Init, (uint32_t)&self->duel, Duel_SetupSeat, Duel_SetupOrder, Duel_Seed);
    self->popup.obj = 0;
    self->popup.vtbl = ADDR(PopupRef_Vtable);
    self->popup.next = NULL;
    self->popup.prev = NULL;

    uint32_t map_key[2];
    uint32_t map_entry;
    map_key[0] = ORIG_STACK(uint32_t, 0x1c);
    map_key[1] = ORIG_STACK(uint32_t, 0x20);
    uint8_t *overlays = (uint8_t *)&self->overlays_vtbl;
    CALL(Vector_Construct, overlays + 4);
    FIELD(uint32_t, overlays, 0x0) = ADDR(ObjectList_Vtable);
    map_entry = (uint32_t)overlays;
    CALL(Map_InsertObjectList, (uint8_t *)ADDR(ObjectList_Set), map_key, &map_entry);

    self->tutorial.obj = 0;
    self->tutorial.vtbl = ADDR(TutorialRef_Vtable);
    self->tutorial.next = NULL;
    self->tutorial.prev = NULL;

    self->vtbl = ADDR(DuelField_Vtable);
    uint32_t phase_buttons = Phase_Buttons;
    uint32_t setup_order = Duel_SetupOrder;
    FIELD(uint32_t, (uint8_t *)phase_buttons, 0x144) = setup_order;

    return (uint8_t *)self;
}

/* forwards an argument to two virtual methods, each reading the vtable afresh */
GAME_FN(0x44c6e0, THISCALL, uint32_t, Screen_CallBothHooks, (void *screen, uint32_t arg)) {
    VCALL(screen, 0x04, arg);
    return VCALL(screen, 0x08, arg);
}

/* reads the screen's unknown_08 flag */
GAME_FN(0x44c700, THISCALL, uint8_t, Screen_GetFlag, (Screen *screen)) {
    return screen->unknown_08;
}

/* builds one of the three counted piles and makes sure their shared layout is loaded */
static void ConstructDeckPile(Pile *pile, uint8_t alloc_byte) {
    CALL(CardView_Construct, pile, 0);
    pile->count = 0;
    pile->vtbl = ADDR(Pile_Vtable);
    pile->layer = 0x100;
    pile->active = 0;
    if (Pile_PictureRefs++ == 0) {
        Layout *pictures = (Layout *)CALL(Mem_Alloc, 0x8c);
        if (pictures != NULL) {
            CALL(ImageList_Construct, pictures);
            pictures->name.alloc = alloc_byte;
            CALL(String_Tidy, &pictures->name, 0);
            pictures->list.vtbl = ADDR(Layout_Vtable);
        }
        Pile_Pictures = pictures;
        CALL(ImageList_LoadGameFile, pictures, STR(0x5eba20, "duel/card/deck.txt"));
    }
}

/* The card views of one player's side. */
GAME_FN(0x44c730, THISCALL, uint8_t *, SideViews_Construct, (SideViews *side)) {
    /* the allocator byte is the high byte of the object's own address */
    uint8_t alloc_byte = ORIG_STACK(uint8_t, 0xf);
    side->hand.alloc = alloc_byte;
    side->hand.first = NULL;
    side->hand.last = NULL;
    side->hand.end = NULL;
    CALL(Array_ConstructEach, side->table, 0x10, 16, AT_SharedRef_InitEmptyCardView, AT_SharedRef_DestructCardView);
    CALL(Array_ConstructEach, side->table + 16, 0x10, 5, AT_SharedRef_InitEmptyCardView, AT_SharedRef_DestructCardView);
    ConstructDeckPile(&side->deck, alloc_byte);
    ConstructDeckPile(&side->fusion, alloc_byte);
    ConstructDeckPile(&side->grave, alloc_byte);
    CALL(BanishedPile_Construct, &side->banished);
    return (uint8_t *)side;
}

/* lets go of the shared pile pictures when the last pile that uses them is gone */
static void ReleasePilePictures(void) {
    Pile_PictureRefs--;
    if (Pile_PictureRefs != 0)
        return;
    if (Pile_Pictures) {
        VCALL(Pile_Pictures, IMAGELIST_DELETE, 1);
        Pile_Pictures = NULL;
    }
}

/* lets go of the shared card back pictures and the icon list when the last card view is gone */
static void ReleaseCardViewPictures(void) {
    CardView_Refs--;
    if (CardView_Refs != 0)
        return;
    if (CardView_BackPictures) {
        CALL(CardPictures_Delete, CardView_BackPictures, 1);
        CardView_BackPictures = 0;
    }
    if (CardView_Icons) {
        VCALL(CardView_Icons, IMAGELIST_DELETE, 1);
        CardView_Icons = NULL;
    }
}

/* destructs one of the piles: its vtable and shared pictures, then the CardView base destructor */
static void DestructPile(Pile *pile) {
    pile->vtbl = ADDR(Pile_Vtable);
    ReleasePilePictures();
    CALL(CardView_Destruct, pile);
}

/* the CardView base destructor, which the original wrote out for the grave and fusion piles */
static void DestructCardViewBase(Pile *pile) {
    CardView *view = (CardView *)pile;
    view->vtbl = ADDR(CardView_Vtable);
    ReleaseCardViewPictures();
    CALL(NumberFont_Destruct, (NumberFont *)&view->number_vtbl);
    CALL(CardArt_Destruct, &view->art);
    CALL(ScreenObject_Destruct, view);
}

GAME_FN(0x44c9a0, THISCALL, void, SideViews_Destruct, (SideViews *self)) {
    DestructPile(&self->banished);

    Pile *pile = &self->grave;
    pile->vtbl = ADDR(Pile_Vtable);
    ReleasePilePictures();
    DestructCardViewBase(pile);

    pile = &self->fusion;
    pile->vtbl = ADDR(Pile_Vtable);
    ReleasePilePictures();
    DestructCardViewBase(pile);

    DestructPile(&self->deck);

    CALL(Array_DestructEach, &self->table[16], 0x10, 5, AT_SharedRef_DestructCardView);
    CALL(Array_DestructEach, &self->table, 0x10, 0x10, AT_SharedRef_DestructCardView);

    SharedRef *ref = (SharedRef *)self->hand.first;
    SharedRef *end = (SharedRef *)self->hand.last;
    while (ref != end) {
        VCALL(ref, 0, 0);   /* each reference's own virtual destructor */
        ref++;
    }
    CALL(Mem_Free, self->hand.first);
    self->hand.first = NULL;
    self->hand.last = NULL;
    self->hand.end = NULL;
}

GAME_DELETE(0x44cc20, CardPictures_Delete, CardArt_Destruct)

/* destructor: drops the shared number font pictures when the last user is gone, then the base part */
GAME_FN(0x44cc40, THISCALL, uint32_t, LifeDisplay_Destruct, (LifeDisplay *self)) {
    self->digits.vtbl = ADDR(NumberFont_Vtable);
    NumberFont_Users--;
    if (NumberFont_Users == 0 && NumberFont_Pictures) {
        VCALL(NumberFont_Pictures, IMAGELIST_DELETE, 1);
        NumberFont_Pictures = NULL;
    }
    return CALL(ScreenObject_Destruct, self);
}

GAME_FN(0x44ccc0, THISCALL, void, DuelTransition_Destruct, (void *self)) {
    *(uint32_t *)self = ADDR(DuelTransition_Vtable);
    DuelTransition_Instance = 0;
}

GAME_FN(0x44cce0, THISCALL, uint32_t *, DuelTransition_Delete, (uint32_t *self, uint32_t flags)) {
    *self = ADDR(DuelTransition_Vtable);
    DuelTransition_Instance = 0;
    if (flags & 1)
        CALL(Mem_Free, self);
    return self;
}

GAME_FN(0x44cd10, THISCALL, void, DuelPointer_Destruct, (void *self)) {
    *(uint32_t *)self = ADDR(DuelPointer_Vtable);
}

GAME_FN(0x44cd20, THISCALL, uint32_t, DuelPointer_Delete, (uint32_t *self, uint8_t flags)) {
    *self = ADDR(DuelPointer_Vtable);
    if (flags & 1)
        CALL(Mem_Free, self);
    return (uint32_t)self;
}

GAME_DELETE(0x44cd40, PlaceMarks_Delete, PlaceMarks_Destruct)

/* Destructor: forgets this object's map entries, then destroys and frees the marks */
GAME_FN(0x44cd60, THISCALL, void, PlaceMarks_Destruct, (PlaceMarks *self)) {
    uint32_t key;
    uint32_t erased;
    uint32_t *upper;
    uint32_t *lower;
    uint32_t *entry;
    Vector *marks;
    SharedRef *ref;
    SharedRef *last;

    self->vtbl = ADDR(ObjectList_Vtable);

    key = (uint32_t)self;
    upper = (uint32_t *)CALL(DwordMap_UpperBound, &ObjectList_Set, &key);
    lower = (uint32_t *)CALL(DwordMap_LowerBound, &ObjectList_Set, &key);
    entry = lower;
    while (entry != upper) {
        CALL(DwordMap_Next, &entry);
    }
    CALL(DwordMap_EraseRange, &ObjectList_Set, &erased, lower, upper);

    marks = self ? &self->marks : NULL;
    last = (SharedRef *)marks->last;
    ref = (SharedRef *)marks->first;
    while (ref != last) {
        VCALL(ref, 0, 0);
        ref++;
    }
    CALL(Mem_Free, marks->first);
    marks->first = NULL;
    marks->last = NULL;
    marks->end = NULL;
}

GAME_DELETE(0x44ce30, ChainMarks_Delete, ChainMarks_Destruct)

/* unregisters this object's key range, then destroys and frees its chain marks */
GAME_FN(0x44ce50, THISCALL, uint32_t, ChainMarks_Destruct, (ChainMarks *self)) {
    uint32_t key;
    uint32_t upper, lower, iter, out;
    Vector *marks;
    uint8_t *end, *entry;
    uint32_t ret;

    self->unknown_00 = ADDR(ObjectList_Vtable);

    key = (uint32_t)(uintptr_t)self;
    upper = CALL(DwordMap_UpperBound, (uint32_t *)ADDR(ObjectList_Set), &key);
    lower = CALL(DwordMap_LowerBound, (uint32_t *)ADDR(ObjectList_Set), &key);
    iter = lower;
    while (iter != upper) {
        CALL(DwordMap_Next, &iter);
    }
    CALL(DwordMap_EraseRange, (uint32_t *)ADDR(ObjectList_Set), &out, lower, upper);

    marks = self ? &self->marks : NULL;
    end = marks->last;
    entry = marks->first;
    while (entry != end) {
        uint32_t vtbl = *(uint32_t *)entry;
        CALL_THIS(*(uint32_t *)vtbl, entry, 0);
        entry += 0x10;
    }

    ret = CALL(Mem_Free, marks->first);
    marks->first = NULL;
    marks->last = NULL;
    marks->end = NULL;
    return ret;
}

GAME_DELETE(0x44cf20, DuelField_Delete, DuelField_Destruct)

/* Destructor: only sets the base vtable */
GAME_FN(0x44cf40, THISCALL, void, Screen_DestructBase, (Screen *self)) {
    self->vtbl = ADDR(Screen_BaseVtable);
}

/* Scalar deleting destructor: installs the base vtable and frees the object if bit 0 of flags is set */
GAME_FN(0x44cf50, THISCALL, uint32_t, Screen_DeleteUnused, (Screen *self, uint32_t flags)) {
    self->vtbl = ADDR(Screen_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}

typedef struct CardViewScreen {
    CardViews views;            /* 0x000 */
    ScreenObject object;        /* 0x8c0 */
    uint8_t unknown_8d0[8];
    ImageList pictures;         /* 0x8d8 */
    String name;                /* 0x954 */
    Surface surface;            /* 0x964 */
} CardViewScreen;
_Static_assert(offsetof(CardViewScreen, object) == 0x8c0, "CardViewScreen.object");
_Static_assert(offsetof(CardViewScreen, pictures) == 0x8d8, "CardViewScreen.pictures");
_Static_assert(offsetof(CardViewScreen, name) == 0x954, "CardViewScreen.name");
_Static_assert(offsetof(CardViewScreen, surface) == 0x964, "CardViewScreen.surface");

/* Both sides' card views and the affect marks. */
GAME_FN(0x44cf70, THISCALL, uint32_t, CardViews_Destruct, (CardViewScreen *self)) {
    CALL(Surface_Destruct, &self->surface);

    char *text = self->name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }
    self->name.text = NULL;
    self->name.length = 0;
    self->name.room = 0;

    self->pictures.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures, 0x7fffffff);

    Vector *images = &self->pictures.images;
    uint8_t *first = images->first;
    uint8_t *last = images->last;
    CALL_THIS(AT_OwnVec_DestroyRange, images, first, last);
    images->last = first;

    OwnedPtr *picture = (OwnedPtr *)images->first;
    while (picture != (OwnedPtr *)first) {
        CALL(OwnedPtr_Delete, picture, 0);
        picture++;
    }

    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;

    CALL(AssetList_Destruct, &self->pictures);
    CALL(ScreenObject_Destruct, &self->object);

    return CALL(Array_DestructEach, &self->views, sizeof(SideViews), 2, AT_SideViews_Destruct);
}

static void Name_Free(String *name)
{
    char *text = name->text;
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = (uint8_t)(users - 1);
    }
    String_Reset(name);
}

static void MatchPictures_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    CALL(OwnVec_Erase, &layout->list.images, layout->list.images.first, layout->list.images.last);
    CALL(OwnVec_Clear, &layout->list.images);
    CALL(AssetList_Destruct, layout);
}

static void Images_Destroy(Vector *images)
{
    CALL(OwnVec_Erase, images, images->first, images->last);
    CALL(OwnVec_DestroyRange, images->first, images->last);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
}

static void LifePictures_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    Images_Destroy(&layout->list.images);
    CALL(AssetList_Destruct, layout);
}

/* the two life displays and their pictures, the part of DuelField from life on */
typedef struct LifePanel {
    LifeDisplay life[2];
    Layout life_pictures;
    Layout match_pictures;
} LifePanel;

GAME_FN(0x44d0d0, THISCALL, uint32_t, LifePanel_Destruct, (LifePanel *self)) {
    MatchPictures_Destruct(&self->match_pictures);
    LifePictures_Destruct(&self->life_pictures);
    return CALL(Array_DestructEach, self->life, sizeof(LifeDisplay), 2, AT_LifeDisplay_Destruct);
}

static void ButtonPictures_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    CALL(OwnVec_Erase, &layout->list.images, layout->list.images.first, layout->list.images.last);
    CALL(OwnVec_Clear, &layout->list.images);
    CALL(AssetList_Destruct, layout);
}

static void NamePictures_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    Images_Destroy(&layout->list.images);
    CALL(AssetList_Destruct, layout);
}

/* the phase buttons and the phase name banner inside them */
GAME_FN(0x44d250, THISCALL, uint32_t, DuelPhase_DestructParts, (PhaseButtons *self)) {
    ButtonPictures_Destruct(&self->pictures);
    NamePictures_Destruct(&self->name.pictures);
    CALL(ScreenObject_Destruct, &self->name);
    return CALL(ScreenObject_Destruct, self);
}

/* deletes the pictures and gives back the vector's memory */
static void Destruct_Images_Destroy(Vector *images)
{
    OwnedPtr *first = (OwnedPtr *)images->first;
    OwnedPtr *last = (OwnedPtr *)images->last;
    for (OwnedPtr *picture = first; picture != last; picture++)
        CALL(OwnedPtr_Delete, picture, 0);
    images->last = (uint8_t *)first;
    CALL(Mem_Free, first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
}

static void Layout_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    Destruct_Images_Destroy(&layout->list.images);
    CALL(AssetList_Destruct, layout);
}

GAME_FN(0x44d3e0, THISCALL, uint32_t, HelpWindow_Destruct, (uint8_t *self)) {
    Layout_Destruct((Layout *)(self + 0x1c));
    return CALL(ScreenObject_Destruct, self);
}

/* destructor of a large game object: tears down its members in reverse order and resets vtables */
GAME_FN(0x44d500, THISCALL, void, DuelField_Destruct, (uint8_t *self)) {
    uint8_t *object, *pictures;
    uint32_t key;

    object = self + 0x1338;
    FIELD(uint32_t, object, 0) = ADDR(TutorialRef_Vtable);
    CALL(SharedRef_Release, object);
    FIELD(uint32_t, object, 0) = ADDR(BaseRef_Vtable);

    object = self + 0x1324;
    FIELD(uint32_t, object, 0) = ADDR(ObjectList_Vtable);
    key = (uint32_t)object;
    CALL(DwordMap_EraseKey, ADDR(ObjectList_Set), &key);
    CALL(Vector_DestroyAll, object ? (uint32_t)(object + 4) : 0);

    object = self + 0x1304;
    FIELD(uint32_t, object, 0) = ADDR(PopupRef_Vtable);
    CALL(SharedRef_Release, object);
    FIELD(uint32_t, object, 0) = ADDR(BaseRef_Vtable);

    object = self + 0x12ec;
    FIELD(uint32_t, object, 0) = ADDR(ObjectList_Vtable);
    key = (uint32_t)object;
    CALL(DwordMap_EraseKey, ADDR(ObjectList_Set), &key);
    CALL(Vector_DestroyAll, object ? (uint32_t)(object + 4) : 0);

    object = self + 0x12d8;
    FIELD(uint32_t, object, 0) = ADDR(ObjectList_Vtable);
    key = (uint32_t)object;
    CALL(DwordMap_EraseKey, ADDR(ObjectList_Set), &key);
    CALL(Vector_DestroyAll, object ? (uint32_t)(object + 4) : 0);

    object = self + 0x1230;
    pictures = object + 0x1c;
    CALL(String_Tidy, pictures + 0x7c, 1);
    CALL(ImageList_Destruct, pictures);
    CALL(ScreenObject_Destruct, object);

    object = self + 0x1160;
    CALL(NumberFont_Destruct, object + 0xc4);
    pictures = object + 0x38;
    CALL(String_Tidy, pictures + 0x7c, 1);
    CALL(ImageList_Destruct, pictures);
    CALL(ScreenObject_Destruct, object);

    object = self + 0x1008;
    CALL(Layout_Destruct, object + 0xb8);
    CALL(DuelPhaseName_Destruct, object + 0x10);
    CALL(ScreenObject_Destruct, object);

    object = self + 0xe68;
    FIELD(uint32_t, self, 0x1000) = ADDR(DuelPointer_Vtable);
    pictures = object + 0x10c;
    CALL(String_Tidy, pictures + 0x7c, 1);
    CALL(ImageList_Destruct, pictures);
    CALL(Layout_Destruct, object + 0x80);
    CALL(Array_DestructEach, object, 0x40, 2, AT_LifeDisplay_Destruct);

    object = self + 0x47c;
    CALL(AffectMarks_Destruct, object + 0x8c0);
    CALL(Array_DestructEach, object, 0x460, 2, AT_SideViews_Destruct);

    object = self + 0x310;
    CALL(SharedRef_DestructLayer, object + 0x15c);
    CALL(ScreenObject_Destruct, object + 0x140);
    CALL(Layout_Destruct, object + 0xb4);
    CALL(Layout_Destruct, object + 0x28);
    CALL(ScreenObject_Destruct, object);

    object = self + 0x3c;
    CALL(Control_Destruct, object + 0x26c);
    CALL(Layout_Destruct, object + 0x1e0);
    CALL(CardInfo_Destruct, object);

    FIELD(uint32_t, self, 0x10) = ADDR(DuelTransition_Vtable);
    DuelTransition_Instance = 0;
    FIELD(uint32_t, self, 0) = ADDR(Screen_BaseVtable);
}

GAME_DELETE(0x44d820, Screen_DeleteBase, Screen_DestructBase)

/* deletes the pictures and gives back the vector's memory */
static void DuelPhaseNameDestruct_Images_Destroy(Vector *images)
{
    OwnedPtr *first = (OwnedPtr *)images->first;
    OwnedPtr *last = (OwnedPtr *)images->last;
    for (OwnedPtr *picture = first; picture != last; picture++)
        CALL(OwnedPtr_Delete, picture, 0);
    images->last = (uint8_t *)first;
    /* the deletes may have changed the vector, so it's read again */
    for (OwnedPtr *picture = (OwnedPtr *)images->first; picture != first; picture++)
        CALL(OwnedPtr_Delete, picture, 0);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
}

static void Destruct_Layout_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    DuelPhaseNameDestruct_Images_Destroy(&layout->list.images);
    CALL(AssetList_Destruct, layout);
}

GAME_FN(0x44d840, THISCALL, uint32_t, DuelPhaseName_Destruct, (PhaseName *self)) {
    Destruct_Layout_Destruct(&self->pictures);
    return CALL(ScreenObject_Destruct, self);
}

/* brings up the duel screen: input, the mode's helper objects and the pile displays */
GAME_FN(0x44d960, THISCALL, uint32_t, DuelField_Init, (DuelField *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    CALL(KeyBindings_IgnoreUntilUpdate, ((Game *)self->game)->keys);
    VCALL(&((Game *)self->game)->mouse, 0x18);

    DuelField_Instance = self;
    self->draw_mask = 1;
    Match_Result = 0;

    Game *game = (Game *)self->game;
    self->hover_frames = 0;
    FIELD(Stage *, self, 0x34) = &game->stage;

    if (Duel_Mode == 6) {
        SharedRef *ref = &self->tutorial;
        VCALL(ref, 4);

        uint32_t tutorial = 0;
        uint32_t memory = CALL(Mem_Alloc, 0x238);
        FIELD(uint32_t, frame, 0x10) = memory;
        if (memory)
            tutorial = CALL(Tutorial_Construct, memory);

        ref->obj = (void *)tutorial;
        ref->prev = ref;
        ref->next = ref;
    }

    if (Duel_Mode == MODE_NETWORK) {
        uint32_t chat = 0;
        uint32_t memory = CALL(Mem_Alloc, 0x1c0);
        FIELD(uint32_t, frame, 0x10) = memory;
        if (memory)
            chat = CALL(Chat_Construct, memory);

        SharedRef *ref = (SharedRef *)(frame + 0x14);
        ref->obj = NULL;
        ref->vtbl = ADDR(EffectRef_Vtable);
        ref->prev = NULL;
        ref->next = NULL;

        CALL_THIS(EffectRef_Vtable[1], ref);

        if (chat) {
            ref->obj = (void *)chat;
            ref->prev = ref;
            ref->next = ref;
        }

        CALL(Vector_InsertEffectRefs, &self->overlays, self->overlays.last, 1, ref);

        ref->vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, ref);
        ref->vtbl = ADDR(BaseRef_Vtable);
    }

    /* empties the hand: the position lists go back to their starts, the piles get no thickness */
    uint32_t old_last = Hand_PositionsLast[0];
    uint32_t first = Hand_PositionsFirst[0];
    Hand_CardCount[0] = 0;
    Hand_CardCount[1] = 0;
    FIELD(uint32_t, frame, 0x10) = old_last;

    uint32_t old_end = Hand_PositionsEnd;
    Hand_PositionsLast[0] = first;
    uint32_t start = Hand_PositionsStart;
    Hand_PositionsEnd = start;
    FIELD(uint32_t, frame, 0x10) = old_end;

    Pile_DeckThickness[1] = 0;
    Pile_DeckThickness[0] = 0;
    Pile_GraveThickness[1] = 0;
    Pile_GraveThickness[0] = 0;
    Pile_FusionThickness[1] = 0;
    Pile_FusionThickness[0] = 0;

    CALL(CardViews_SyncPiles, &self->cards);
    return CALL_THIS(AT_DuelField_PlayMusic, self);
}

/* Releases held keys and lets the subobject at game + 0x248 leave the duel screen. */
GAME_FN(0x44db90, THISCALL, uint32_t, DuelField_Exit, (DuelField *self, uint32_t unused)) {
    CALL(KeyBindings_IgnoreUntilUpdate, self->game + 0x410);
    uint32_t game = self->game;
    (void)unused;
    return VCALL(game + 0x248, 0x18);
}

/* Shows a card's details after the cursor rests on it. */
GAME_FN(0x44dbc0, THISCALL, void, DuelField_UpdateHover, (DuelField *self)) {
    struct {
        CardSpot spot;
        uint16_t unused;
        int32_t x;
        int32_t y;
    } *mouse = (void *)guest_frame();

    Cursor_CardObject = 0;
    CardView_HoverGlow = 0;

    VCALL(&((Game *)self->game)->mouse, 4, &mouse->x, &mouse->y);

    if (!self->popup.obj || !(uint8_t)VCALL(self->popup.obj, 0x14))
        CALL(CardViews_HitTest, &self->cards, mouse->x, mouse->y);

    CardView *card = (CardView *)Cursor_CardObject;
    if (!card)
        return;

    if (mouse->x == self->cursor_x && mouse->y == self->cursor_y) {
        if (self->hover_frames++ == 3) {
            uint16_t word = *(uint16_t *)CALL(CardView_GetSpot, card, &mouse->spot);
            mouse->spot.word = word;
            /* only the player's own cards and face up ones are named */
            uint8_t low = (uint8_t)word;
            if ((((Duel_Seats ^ low) & 1) == 0 && (low & 0x3e) != PLACE_DECK << 1) ||
                (FIELD(uint32_t, mouse, 0) & 0x8000))
                VCALL(self->card_panel, 0x24, card->card);
            else
                VCALL(self->card_panel, 0x24, 0);
        }
    } else {
        self->hover_frames = 0;
    }
    self->cursor_x = mouse->x;
    self->cursor_y = mouse->y;
}

/* Closes the popup through its shared reference when the object's byte at +4 is clear. */
GAME_FN(0x44dcd0, THISCALL, uint32_t, DuelField_CloseDonePopup, (DuelField *self)) {
    uint32_t popup = FIELD(uint32_t, self, 0x1308);
    if (popup != 0 && FIELD(uint8_t, popup, 4) == 0) {
        uint32_t vtbl = FIELD(uint32_t, self, 0x1304);
        return CALL_THIS(FIELD(uint32_t, vtbl, 4), (uint8_t *)self + 0x1304);
    }
    return popup;
}

/* the DuelTransition object inside DuelField */
struct duel_transition {
    uint32_t vtbl;
    uint8_t covering;
    uint8_t pad_05[7];
    uint32_t level;     /* 0 to 0x100 */
};

static Stage *duel_stage(DuelField *field) {
    return &((Game *)field->game)->stage;
}

static void draw_layer(DuelField *field, int index, uint32_t target) {
    uint32_t layer = CALL(Stage_GetLayer, duel_stage(field), index);
    VCALL(layer, SURFACE_DRAW, target, 0, 0, 0, 0, 0);
}

static void leave_to_next_screen(DuelField *field) {
    CALL(Transition_Start, duel_stage(field), 0x2a, 0x10, 0, 0x100);
}

/* One frame of the duel screen: steps the duel, lays out and draws the cards, and when the duel has
 * ended asks the scene stack for the next screen. */
GAME_FN(0x44dd00, THISCALL, uint32_t, DuelField_Update, (DuelField *field, uint32_t target)) {
    uint32_t step = 0;
    struct duel_transition *transition = (struct duel_transition *)field->transition;

    CALL(DuelField_CloseDonePopup, field);

    if (!transition->covering && !transition->level) {
        CALL(DuelField_UpdateHover, field);
        step = CALL_THIS(AT_Duel_UpdateInputAndStep, &field->duel);
        CALL(Hand_EaseCardPositions);
        CALL(ScreenObject_UpdateAll, field->draw_mask);
        CALL(CardViews_LayOut, &field->cards);
        CALL(ScreenObject_DrawAll, target, field->draw_mask);
    } else if (transition->covering == 1 && transition->level == 0x100) {
        step = CALL_THIS(AT_Duel_UpdateInputAndStep, &field->duel);
        CALL(ScreenObject_UpdateAll, 2);
        CALL(ScreenObject_DrawAll, target, 2);
    }

    CALL(DuelTransition_Draw, transition, target);

    if (step != 0) {
        uint32_t mode = Duel_Mode;
        if (mode - 3 <= 4) {
            if (mode == 4 || mode == 5 || mode == 7 || mode == 6) {
                draw_layer(field, 1, target);
                leave_to_next_screen(field);
                return VCALL(field->scenes, SCENESTACK_GO_TO, (mode == 6) ? SCREEN_TUTORIAL_MENU : SCREEN_TITLE);
            }
            /* mode == 3: a lost network duel fades the screen out, then the connection is dropped */
            if (CALL(Net_IsLost) != 0) {
                Stage *stage;
                draw_layer(field, 1, target);
                draw_layer(field, 2, target);
                stage = duel_stage(field);
                if (!stage->layers[2].obj) {
                    CALL(SharedRef_Set, &stage->layers[2], CALL(Surface_MakeNew));
                    VCALL(stage->layers[2].obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
                    ((Surface *)stage->layers[2].obj)->keep_pixels = 1;
                }
                CALL(Surface_FadeRect, stage->layers[2].obj, 0x80, 0);
                leave_to_next_screen(field);
            }
            CALL(NetPeer_Disconnect);
        }
        return VCALL(field->scenes, SCENESTACK_GO_TO, SCREEN_RESULT);
    }

    if (Duel_Mode == 4 && (CALL(Keys_IsPressed, Keys_Object, 0) & 0xff) != 0) {
        draw_layer(field, 1, target);
    } else {
        uint32_t layer;
        if (CALL(Duel_IsMode5Or7) == 0) return 0;
        if (((GameKeys *)Keys_Object)->idle_frames != 0) {
            if ((VCALL(Mouse_Object, MOUSE_IS_PRESSED2) & 0xff) == 0) {
                uint32_t pressed = VCALL(Mouse_Object, MOUSE_IS_PRESSED1);
                if ((pressed & 0xff) == 0) return pressed;
            }
        }
        layer = whole_screen((uint8_t *)&duel_stage(field)->layers[1]);
        VCALL(layer, SURFACE_DRAW, target, 0, 0, 0, 0, 0);
    }

    leave_to_next_screen(field);
    VCALL(field->scenes, SCENESTACK_GO_TO, SCREEN_TITLE);
    return CALL(Audio_FadeOutEffects, 0);
}

/* returns the object's data pointer at offset 4, falling back to a global default when NULL */
GAME_FN(0x44e050, THISCALL, uint32_t, SharedRef_GetNameText, (SharedRef *self)) {
    uint32_t text = (uint32_t)self->obj;
    if (text == 0) {
        text = ADDR(String_Empty);
    }
    return text;
}
