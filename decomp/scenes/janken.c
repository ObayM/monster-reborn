/* Rock paper scissors before a duel */
#include "../types/asset_list.h"
#include "../types/game.h"
#include "../types/janken.h"
#include "../pictures.h"

GAME_EMPTY_INIT(0x45e640, Janken_StaticInit)

static void Release_Text(char *text) {
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
}

/* Sets up the rock paper scissors screen and its pictures. A network game shows both player names,
 * and a finished match goes straight to the result. */
GAME_FN(0x45e670, THISCALL, void, Janken_Init, (Janken *self)) {
    uint8_t file_alloc, folder_alloc;
    uint32_t file[4], folder[4], path[4];
    String copy;

    CALL(KeyBindings_IgnoreUntilUpdate, ((Game *)self->game)->keys);
    VCALL(&((Game *)self->game)->mouse, 0x18);

    uint32_t file_string = CALL(String_Construct, file, STR(0x5ebefc, "janken/janken.txt"), &file_alloc);
    uint32_t folder_string = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &folder_alloc);
    CALL(String_Concat, path, folder_string, file_string);
    VCALL(&self->pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, file, 1);

    self->unknown_e8 = 0;
    self->left = 200;
    self->right = 600;
    self->upper_top = 50;
    self->upper_bottom = 250;
    self->lower_top = 350;
    self->lower_bottom = 550;

    Surface *hand = (Surface *)CALL(ImageList_Get, &self->pictures, 0x19);
    VCALL(hand, SURFACE_GET_SIZE, &self->card_width, &self->card_height);

    self->speed = 0;
    uint32_t random = CALL(Random_Next, ADDR(Rand_Twister));
    uint32_t width = self->card_width;
    self->rounds = 0;
    self->their_scroll = ((random % 3 + 5) * width) << 8;
    self->my_scroll = (width * 5) << 8;
    self->other_pick = -1;
    self->pick = -1;
    self->net_stage = 0;
    self->other_requested = -1;
    self->turn_choice = -1;
    self->net_done = 0;
    CALL(Sound_Play, 0x20000002, 0xf);

    int decided = 0;
    uint32_t duel_count = 0;
    uint32_t result = 0;
    if (CALL(Duel_IsMatch)) {
        duel_count = Match_DuelCount;
        if (duel_count > 1) {
            result = GAME_VAR(uint8_t, 0x5f3256 + duel_count);
            if ((int32_t)result > 0 && (int32_t)result <= 2)
                decided = 1;
        }
    }
    if (decided) {
        int32_t card_width = self->card_width;
        int32_t half_gap = (800 - card_width) / 2;
        int32_t scroll = (int32_t)((uint32_t)(card_width * 8 - card_width - half_gap) << 8);
        self->unknown_9c = 400;
        self->result = result - 1 != 0 ? 1 : 2;
        self->my_scroll = scroll;
        self->their_scroll = scroll;
        self->other_pick = 7;
        self->pick = 7;
        uint32_t turn = CALL(Random_Next, ADDR(Rand_Twister));
        self->state = 6;
        self->turn_choice = turn & 1;
    } else {
        if (CALL(Duel_IsNetGame)) {
            uint32_t *name = &Lan_MyNameText;
            uint8_t *font = (uint8_t *)self + 0x184;
            do {
                uint32_t language = CALL(Language_AdjustId, 1);
                CALL(Font_SetFaceByIndex, font, language);
                CALL(Font_SetColor, font, 0xffff);
                CALL(Font_SetShadowColor, font, 0xffffffff);
                CALL(Font_SetWeight, font, 700);
                CALL(Font_SetHeight, font, 18);

                uint32_t text_addr, length, char_index;
                text_addr = ADDR(String_Empty);
                if (*name != 0) text_addr = *name;
                copy.alloc = folder_alloc;
                copy.text = NULL;
                copy.length = 0;
                copy.room = 0;
                length = 0;
                while (((const uint8_t *)text_addr)[length] != 0) length++;
                if ((uint8_t)CALL(String_Reserve, &copy, length, 1) != 0) {
                    for (char_index = 0; char_index < length; char_index++)
                        ((uint8_t *)copy.text)[char_index] = ((const uint8_t *)text_addr)[char_index];
                    CALL(String_SetLength, &copy, length);
                }
                CALL(String_Assign, font, &copy);
                Release_Text(copy.text);
                String_Reset(&copy);
                CALL(TextSprite_Draw, font - 0x80);
                name += 4;
                font += 0xdc;
            } while ((int32_t)name < (int32_t)ADDR(Duel_Version));
        }
        self->state = 0;
    }
    self->timer = 0;
}

/* has picture *number loaded, marks it as just used and returns it */
static uint32_t Get_Picture(Janken *self, uint32_t *number) {
    Layout *pictures = &self->pictures;
    VCALL(pictures->list.ref.obj, 0, number);
    uint32_t i = *number;
    VCALL(pictures, ASSETLIST_USE, i, 0xffffffff);
    FIELD(int32_t *, pictures, 0x28)[i] = 0;
    return (uint32_t)((OwnedPtr *)pictures->list.images.first)[i].ptr;
}

/* draws the rock paper scissors screen: the two rows of hands, their decorations and the player names */
GAME_FN(0x45e9f0, THISCALL, void, Janken_DrawBorders, (Janken *self, uint8_t *target)) {
    uint32_t *number = (uint32_t *)((uint8_t *)guest_frame() + 0x18);
    int32_t offset = 0;
    int32_t state = self->state;

    if (state == 3) {
        int32_t timer = self->timer;
        int32_t magnitude = timer < 0 ? -timer : timer;
        if (magnitude > 0x80)
            magnitude = 0x80;
        offset = (400 - self->card_width) / 2 * magnitude * 2;
    } else if (state > 3) {
        offset = (400 - self->card_width) / 2 << 8;
    }

    for (int32_t x = 0; x < 800; x += 200) {
        int32_t hand = (self->my_scroll + (x >= 400 ? -offset : offset)) / 0x300 % 6;
        *number = hand + 0x21;
        uint32_t picture = Get_Picture(self, number);
        VCALL(target, SURFACE_DRAW, picture, x, 0, 0, 0, 0);
        if (x == 0 || x == 600) {
            *number = 0x26 - hand;
            picture = Get_Picture(self, number);
            VCALL(target, SURFACE_DRAW, picture, x, self->upper_bottom, 0, 0, 0);
        }
    }

    for (int32_t x = 0; x < 800; x += 200) {
        int32_t hand = (self->their_scroll + (x < 400 ? -offset : offset)) / 0x300 % 6;
        *number = hand + 0x21;
        uint32_t picture = Get_Picture(self, number);
        VCALL(target, SURFACE_DRAW, picture, x, self->lower_bottom, 0, 0, 0);
        if (x == 0 || x == 600) {
            *number = 0x26 - hand;
            picture = Get_Picture(self, number);
            VCALL(target, SURFACE_DRAW, picture, x, 300, 0, 0, 0);
        }
    }

    static const uint32_t counter_offsets[4] = {0xc, 0x34, 0x4c, 0x24};
    static const uint32_t counter_numbers[4] = {1, 6, 9, 4};
    for (int32_t i = 0; i < 4; i++) {
        *number = counter_numbers[i];
        int32_t spot = FIELD(int32_t, self->pictures.list.names, counter_offsets[i]);
        uint32_t picture = Get_Picture(self, number);
        VCALL(target, 0x4c, picture, spot / 1000, spot % 1000, 0, 0, 0);
    }

    state = self->state;
    int32_t height = 0x100;
    if (state == 1) {
        height = (self->timer << 8) / 8 + 0x100;
        if (height < 0x100)
            height = 0x100;
    }
    if (state == 2) {
        height = 0x200 - (self->timer << 8) / 8;
        if (height < 0x100)
            height = 0x100;
    }
    if (state == 3) {
        int32_t timer = self->timer;
        int32_t magnitude = timer < 0 ? -timer : timer;
        if (magnitude > 0x80)
            magnitude = 0x80;
        height = (0x80 - magnitude) * 2;
    }

    if (state <= 3) {
        if (height == 0x200) {
            *number = 8;
            uint32_t picture = Get_Picture(self, number);
            VCALL(target, SURFACE_DRAW, picture, self->left, self->upper_bottom, 0, 0, 0);
        } else if (height > 0x100) {
            height -= 0x100;
            *number = 7;
            uint32_t picture = Get_Picture(self, number);
            VCALL(target, SURFACE_DRAW, picture, self->left, self->upper_bottom, 0, 0, 0);
            *number = 8;
            picture = Get_Picture(self, number);
            VCALL(target, 0x18, picture, self->left, self->upper_bottom, height, 0, 0, 0);
        } else if (height == 0x100) {
            *number = 7;
            uint32_t picture = Get_Picture(self, number);
            VCALL(target, SURFACE_DRAW, picture, self->left, self->upper_bottom, 0, 0, 0);
        } else if (height != 0) {
            *number = 7;
            uint32_t picture = Get_Picture(self, number);
            VCALL(target, 0x18, picture, self->left, self->upper_bottom, height, 0, 0, 0);
        }
    }

    if (CALL(Duel_IsNetGame)) {
        VCALL(target, SURFACE_DRAW_ALIGNED, (uint8_t *)self + 0x1e0, 400, 0x10, 0, 0x100);
        VCALL(target, SURFACE_DRAW_ALIGNED, (uint8_t *)self + 0x104, 400, 0x248, 0, 0x100);
    }
}

/* where the layout puts picture n, as x * 1000 + y */
#define DrawReels_SPOT(n) (((AssetEntry *)self->pictures.list.names)[n].priority)

static int32_t Janken_Div256(int32_t value) {
    return (value + ((value >> 31) & 0xff)) >> 8;
}

static int32_t Janken_Half(int32_t value) {
    return (value - (value >> 31)) >> 1;
}

/* has the list load picture n, then marks it as just used */
static int32_t Janken_Load(Janken *self, int32_t n) {
    volatile int32_t number = n;
    ImageList *images = &self->pictures.list;
    void *picker = images->ref.obj;
    VCALL(picker, 0x00, &number);
    VCALL(images, 0x08, (uint32_t)number, 0xffffffff);
    FIELD(int32_t *, images, 0x28)[number] = 0;
    return number;
}

static uint32_t Janken_Picture(Janken *self, int32_t n) {
    OwnedPtr *images = (OwnedPtr *)self->pictures.list.images.first;
    return (uint32_t)images[n].ptr;
}

static uint32_t Janken_DrawAtSpot(Janken *self, Surface *dst, int32_t n) {
    int32_t spot = DrawReels_SPOT(n);
    int32_t number = Janken_Load(self, n);
    uint32_t picture = Janken_Picture(self, number);
    return VCALL(dst, 0x4c, picture, (uint32_t)(spot / 1000), (uint32_t)(spot % 1000), 0, 0, 0);
}

/* draws the two reels of hands, the frames that slide in over them and the labels */
GAME_FN(0x45f0f0, THISCALL, uint32_t, Janken_DrawReels, (Janken *self, Surface *dst)) {
    volatile int32_t out_a, out_b;
    void *device = (void *)(self->game + 0x248);
    VCALL(device, 0x04, &out_a, &out_b);

    int32_t mode = self->state;
    int32_t shift = 0;
    int32_t alpha = 0x100;
    if (mode == 3) {
        int32_t timer = self->timer;
        int32_t magnitude = (timer ^ (timer >> 31)) - (timer >> 31);
        int32_t amount = magnitude > 0x80 ? 0x80 : magnitude;
        int32_t center = 0x190 - self->card_width;
        int32_t scaled;
        center = Janken_Half(center);
        scaled = (int32_t)((uint32_t)center * (uint32_t)amount) * 2;
        shift = Janken_Div256(scaled);
        alpha = (0x80 - amount) * 2;
    }
    if (mode > 3) {
        int32_t center = 0x190 - self->card_width;
        alpha = 0;
        shift = Janken_Half(center);
    }

    int32_t scroll = self->my_scroll;
    int32_t card_width = self->card_width;
    int32_t scroll_pixels = Janken_Div256(scroll);
    int32_t index = scroll_pixels / card_width;
    int32_t x = (-scroll_pixels) % card_width;
    while (x < 0x320) {
        int32_t current = self->other_pick;
        int32_t icon = (current == index) + 0x19;
        int32_t offset = 0;
        if (index < current) offset = shift;
        if (index > current) offset = -shift;
        if (current == index && alpha < 0x100) {
            if (alpha != 0) {
                uint32_t image = CALL(ImageList_Get, &self->pictures.list, (uint32_t)icon);
                VCALL(dst, 0x18, image, (uint32_t)(offset - self->card_width - x + 0x320),
                      self->upper_top, (uint32_t)alpha, 0, 0, 0);
            }
        } else {
            int32_t slot = Janken_Load(self, icon);
            uint32_t sprite = Janken_Picture(self, slot);
            VCALL(dst, SURFACE_DRAW, sprite, (uint32_t)(offset - self->card_width - x + 0x320),
                  self->upper_top, 0, 0, 0);
        }
        x += self->card_width;
        index++;
    }

    scroll = self->their_scroll;
    card_width = self->card_width;
    scroll_pixels = Janken_Div256(scroll);
    index = scroll_pixels / card_width;
    x = (-scroll_pixels) % card_width;
    while (x < 0x320) {
        int32_t current = self->pick;
        int32_t icon = (index % 3 + 2) * 5;
        int32_t offset = 0;
        if (index < current) offset = -shift;
        if (index > current) offset = shift;
        if (current == index) {
            int32_t state = self->state;
            int32_t flag = (state == 2 || (state == 1 && self->their_target != 0)) ? 1 : 0;
            icon += flag + 1;
        }
        if (current == index && alpha < 0x100) {
            if (alpha != 0) {
                int32_t slot = Janken_Load(self, icon);
                uint32_t sprite = Janken_Picture(self, slot);
                VCALL(dst, 0x18, sprite, (uint32_t)(offset + x), self->lower_top, (uint32_t)alpha, 0, 0, 0);
            }
        } else {
            int32_t slot = Janken_Load(self, icon);
            uint32_t sprite = Janken_Picture(self, slot);
            VCALL(dst, SURFACE_DRAW, sprite, (uint32_t)(offset + x), self->lower_top, 0, 0, 0);
        }
        x += self->card_width;
        index++;
    }

    mode = self->state;
    if (mode >= 5) {
        int32_t extent;
        if (mode == 5) {
            int32_t value = (0x80 - self->timer) * 2;
            extent = value < 0 ? 0 : value;
        } else {
            extent = 0;
        }
        if (mode == 5 && self->timer < 0x80) {
            int32_t product = extent * 200;
            int32_t slide = Janken_Div256(product);
            int32_t left = 200 - slide;
            int32_t right = slide + 0x226;
            int32_t slot = Janken_Load(self, 0x21);
            uint32_t sprite = Janken_Picture(self, slot);
            CALL(Sprite_DrawRotated, dst, sprite, (uint32_t)left, self->upper_top, 0x5a, 0x10000);

            slot = Janken_Load(self, 0x21);
            sprite = Janken_Picture(self, slot);
            CALL(Sprite_DrawRotated, dst, sprite, (uint32_t)left, self->lower_top, 0x5a, 0x10000);

            slot = Janken_Load(self, 0x21);
            sprite = Janken_Picture(self, slot);
            CALL(Sprite_DrawRotated, dst, sprite, (uint32_t)right, self->upper_top, 0x5a, 0x10000);

            slot = Janken_Load(self, 0x21);
            sprite = Janken_Picture(self, slot);
            CALL(Sprite_DrawRotated, dst, sprite, (uint32_t)right, self->lower_top, 0x5a, 0x10000);
        }

        {
            int32_t product = extent * 200;
            int32_t slide = Janken_Div256(product);
            int32_t stat_x = DrawReels_SPOT(0x27);
            int32_t slot = Janken_Load(self, 0x27);
            uint32_t sprite = Janken_Picture(self, slot);
            VCALL(dst, SURFACE_COPY_KEYED, sprite, (uint32_t)(-slide - stat_x / 1000), self->upper_top, 0, 0, 0);

            stat_x = DrawReels_SPOT(0x27);
            slot = Janken_Load(self, 0x27);
            sprite = Janken_Picture(self, slot);
            VCALL(dst, SURFACE_COPY_KEYED, sprite, (uint32_t)(-slide - stat_x / 1000), self->lower_top, 0, 0, 0);

            int32_t stat_y = DrawReels_SPOT(0x28);
            slot = Janken_Load(self, 0x28);
            sprite = Janken_Picture(self, slot);
            VCALL(dst, SURFACE_COPY_KEYED, sprite, (uint32_t)(slide - stat_y / 1000 + self->right),
                  self->upper_top, 0, 0, 0);

            stat_y = DrawReels_SPOT(0x28);
            slot = Janken_Load(self, 0x28);
            sprite = Janken_Picture(self, slot);
            VCALL(dst, SURFACE_COPY_KEYED, sprite, (uint32_t)(slide - stat_y / 1000 + self->right),
                  self->lower_top, 0, 0, 0);
        }
    }

    Janken_DrawAtSpot(self, dst, 0);
    Janken_DrawAtSpot(self, dst, 3);
    Janken_DrawAtSpot(self, dst, 2);
    return Janken_DrawAtSpot(self, dst, 5);
}

/* looks up a hand frame in the picture list and has it loaded */
static void Prepare_Hand(Janken *self, uint32_t *slot, uint32_t frame) {
    ImageList *list = &self->pictures.list;
    uint32_t drawer = (uint32_t)list->ref.obj;
    *slot = frame;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, drawer, 0), 0), drawer, slot);
    VCALL(list, 8, *slot, 0xffffffff);
    FIELD(uint32_t, FIELD(uint32_t, list, 0x28), *slot * 4) = 0;
}

static uint32_t Hand_Image(Janken *self, uint32_t slot) {
    OwnedPtr *images = (OwnedPtr *)self->pictures.list.images.first;
    return (uint32_t)images[slot].ptr;
}

/* the sizes go in as pointers because the get-size call may or may not write them */
static void Hand_Size(Janken *self, uint32_t slot, int32_t *width, int32_t *height) {
    uint32_t image = Hand_Image(self, slot);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, image, 0), SURFACE_GET_SIZE), image, width, height);
}

/* Draws the two hands of the janken screen while their reels spin, and the round marker once shown */
GAME_FN(0x45fa60, THISCALL, void, Janken_DrawHands, (Janken *self, uint32_t target, uint32_t alpha)) {
    int32_t state = self->state;
    uint32_t slot;

    if (state < 3) return;
    int32_t blend = 0x100;
    if (state == 3) {
        blend = self->timer;
        if (blend < 0) blend = -blend;
    }
    int flag = state > 4 || (state == 4 && self->timer > 8);
    VCALL(target, 0x44, alpha);

    if (blend == 0x100) {
        /* the sizes start as whatever their slots held */
        int32_t width = blend, height = (int32_t)alpha;
        int32_t marker_y = 0;
        uint32_t add = (flag && self->result == 1) ? 1 : 0;
        uint32_t frame = add + (self->pick % 3) * 5 + 0xd;
        Prepare_Hand(self, &slot, frame);
        Hand_Size(self, slot, &width, &height);
        Prepare_Hand(self, &slot, frame);
        VCALL(target, 0x4c, Hand_Image(self, slot), 400 - width / 2,
              self->lower_bottom - height + 0x20, 0, 0, 0);
        int32_t result = self->result;
        if (result == 1) {
            marker_y = self->lower_bottom - height / 2 + 0x20;
        }
        add = (flag && result == 2) ? 1 : 0;
        frame = add + (self->other_pick % 3) * 5 + 0xd;
        Prepare_Hand(self, &slot, frame);
        Hand_Size(self, slot, &width, &height);
        Prepare_Hand(self, &slot, frame);
        CALL(Sprite_DrawBlendedRotated, target, Hand_Image(self, slot), 0x190,
             height / 2 + self->upper_top - 0x20, 0x100, 0x10000, 0x10000, 0x100);
        if (self->result == 2) {
            marker_y = height / 2 + self->upper_top - 0x20;
        }
        if (flag && marker_y != 0) {
            Prepare_Hand(self, &slot, 0x1c);
            Hand_Size(self, slot, &width, &height);
            Prepare_Hand(self, &slot, 0x1c);
            VCALL(target, 0x4c, Hand_Image(self, slot), 400 - width / 2,
                  marker_y - height / 2, 0, 0, 0);
        }
    } else if (blend > 0x80) {
        int32_t width, height;
        uint32_t frame = (self->pick % 3) * 5 + 0xd;
        Prepare_Hand(self, &slot, frame);
        Hand_Size(self, slot, &width, &height);
        Prepare_Hand(self, &slot, frame);
        int32_t half = blend / 2;
        int32_t slide = blend - 0x80;
        int32_t shown = (int32_t)((uint32_t)slide * (uint32_t)height) / 128;
        CALL(Surface_DrawRotated, target, Hand_Image(self, slot), 0x190,
             self->lower_bottom - shown + height / 2 + 0x20, 0x80 - half, 0x10000, 0x10000, alpha);
        frame = (self->other_pick % 3) * 5 + 0xd;
        Prepare_Hand(self, &slot, frame);
        Hand_Size(self, slot, &width, &height);
        Prepare_Hand(self, &slot, frame);
        shown = (int32_t)((uint32_t)slide * (uint32_t)height) / 128;
        CALL(Surface_DrawRotated, target, Hand_Image(self, slot), 0x190,
             shown + self->upper_top + height / 2 - height - 0x20, 0x180 - half,
             0x10000, 0x10000, alpha);
    }
}

/* this function's stack frame, as far as the picture numbers and what is kept between calls go */
typedef struct DrawFrame {
    uint8_t unknown_00[0x10];
    uint32_t chosen;            /* 0x10 */
    uint32_t turn;              /* 0x14 */
    uint32_t unknown_18;
    int32_t top;                /* 0x1c */
    uint32_t hand;              /* 0x20 */
    uint8_t unknown_24[8];
    uint32_t mark;              /* 0x2c */
} DrawFrame;

/* has picture *number loaded and marks it as just used, its number ends up in i. Uses the locals pictures and i.
 * A macro, to keep the frame as it was */
#define USE_PICTURE(number) \
    (VCALL(pictures->list.ref.obj, 0, number), \
     i = *(number), \
     VCALL(pictures, ASSETLIST_USE, i, 0xffffffff), \
     i = *(number), \
     FIELD(int32_t *, pictures, 0x28)[i] = 0)
#define PICTURE(i) ((uint32_t)((OwnedPtr *)pictures->list.images.first)[i].ptr)

/* draws one side's two hands, turned sideways, and under them the mark of who goes first */
GAME_FN(0x45ffa0, THISCALL, void, Janken_DrawTurnFrame,
    (Janken *self, uint32_t *target, uint32_t seat, int32_t x, int32_t y, int32_t alpha)) {
    DrawFrame *frame = (DrawFrame *)guest_frame();
    Layout *pictures = &self->pictures;
    uint32_t i;

    frame->chosen = self->turn_choice < 0 ? 0xffffffff : (uint32_t)self->turn_choice ^ Duel_SetupSeat;

    if (!(self->state == 5 && self->timer < 0x80)) {
        frame->turn = ((y + 600) / 2) % 6;

        frame->top = seat != 0 ? self->lower_top : self->upper_top;
        frame->hand = frame->turn + 0x21;
        USE_PICTURE(&frame->hand);
        int32_t top = frame->top;
        uint32_t picture = PICTURE(i);
        CALL(Sprite_DrawRotated, target, picture, x, top, 0x5a, 0x10000);

        frame->top = seat != 0 ? self->lower_top : self->upper_top;
        frame->hand = 0x26 - frame->turn;
        USE_PICTURE(&frame->hand);
        top = frame->top;
        picture = PICTURE(i);
        CALL(Sprite_DrawRotated, target, picture, x + 0x15e, top, 0x5a, 0x10000);
    }

    if (alpha >= 0x100) {
        frame->mark = (frame->chosen == seat) + (seat != 0 ? 2 : 0) + 0x1d;
        USE_PICTURE(&frame->mark);
        uint32_t picture = PICTURE(i);
        VCALL(target, SURFACE_DRAW, picture, x + 0x32, y, 0, 0, 0);
    } else if (alpha >= 0) {
        frame->hand = (frame->chosen == seat) + (seat != 0 ? 2 : 0) + 0x1d;
        USE_PICTURE(&frame->hand);
        uint32_t picture = PICTURE(i);
        VCALL(target, 0x18, picture, x + 0x32, y, alpha, 0, 0, 0);
    }
}

/* has the list load the picture for the number in the slot, then marks it as just used; leaves it in surface */
#define LOAD_PICTURE(number) \
    *slot = (number); \
    VCALL(self->pictures.list.ref.obj, 0, slot); \
    wanted = *slot; \
    VCALL(&self->pictures, 8, wanted, 0xffffffffu); \
    image = *slot; \
    ((int32_t *)FIELD(uint32_t, &self->pictures, 0x28))[image] = 0; \
    surface = (uint32_t)((OwnedPtr *)self->pictures.list.images.first)[image].ptr

/* draws the end of the game, once the winner has chosen who starts: the choice rises and the two hands move apart */
GAME_FN(0x460200, THISCALL, void, Janken_DrawTurnChoice, (Janken *self, Surface *dst)) {
    /* the picture number to load and the rectangle to fill */
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x30);
    uint32_t *rect = (uint32_t *)((uint8_t *)guest_frame() + 0x1c);

    /* which hand belongs to the coming turn, or nothing chosen yet */
    int32_t choice = self->turn_choice;
    uint32_t turn;
    int32_t state;

    if (choice < 0) turn = 0xffffffffu;
    else turn = (uint32_t)choice ^ Duel_SetupSeat;

    state = self->state;

    if (state == 5) {
        int32_t rise;
        int32_t timer;
        int32_t fade;
        uint32_t wanted;
        uint32_t image;
        uint32_t surface;
        uint32_t upper_y;

        self->unknown_9c = 400;
        timer = self->timer;
        if (timer < 0x80) {
            rise = 0;
        } else {
            rise = EASE(timer - 0x100) * self->card_height;
            rise >>= 16;
        }

        upper_y = (uint32_t)self->upper_top - (uint32_t)self->card_height + (uint32_t)rise;
        CALL(Janken_DrawTurnFrame, self, dst, 0, self->left, upper_y, 0x100);

        fade = 0xff;
        timer = self->timer;
        if (timer <= 0xff) fade = timer;

        LOAD_PICTURE(7);

        VCALL(dst, 0x18, surface, self->left, self->upper_bottom, fade, 0, 0, 0);

        CALL(Janken_DrawTurnFrame, self, dst, 1, self->left,
             (uint32_t)self->lower_bottom - (uint32_t)rise, 0x100);
        return;
    }

    if (state == 6) {
        uint32_t wanted;
        uint32_t image;
        uint32_t surface;

        self->unknown_9c += (int32_t)((uint32_t)(turn == 1) - (uint32_t)(turn == 0));

        CALL(Janken_DrawTurnFrame, self, dst, 0, self->left, self->upper_top, 0x100);

        LOAD_PICTURE(7);

        VCALL(dst, SURFACE_DRAW, surface, self->left, self->upper_bottom, 0, 0, 0);

        CALL(Janken_DrawTurnFrame, self, dst, 1, self->left, self->lower_top, 0x100);
        return;
    }

    if (state != 7) return;

    {
        uint32_t fading = (turn == 0);
        int32_t timer;
        int32_t slide;
        int32_t slid;
        uint32_t wanted;
        uint32_t image;
        uint32_t surface;
        uint32_t slide_y;
        uint32_t fade;
        int32_t rest_top;
        int32_t half_height;
        int32_t meet;

        self->unknown_9c += (int32_t)((uint32_t)(turn == 1) - fading);

        timer = self->timer;
        slide = (int32_t)((uint32_t)timer - 0x80u);
        if (slide < 0) slid = 0;
        else if (slide > 0x80) slid = 0x80;
        else slid = slide;

        rect[1] = self->upper_top;
        rect[0] = self->left;
        rect[3] = self->lower_bottom;
        rect[2] = self->right;

        VCALL(dst, SURFACE_FILL_RECT, rect);

        if (self->state >= 6) {
            LOAD_PICTURE(0x29);

            VCALL(dst, SURFACE_DRAW, surface, 0xc8, self->upper_bottom, 0, 0, 0);

            LOAD_PICTURE(0x2a);

            VCALL(dst, SURFACE_DRAW, surface, 0x226, self->upper_bottom, 0, 0, 0);
        }

        timer = self->timer;
        if (timer < 0x80) {
            uint32_t fade = ((uint32_t)0x80 - (uint32_t)timer) << 1;

            LOAD_PICTURE(7);

            VCALL(dst, 0x18, surface, self->left, self->upper_bottom, fade, 0, 0, 0);
        }

        timer = self->timer;
        slide_y = turn ? (uint32_t)self->upper_top : (uint32_t)self->lower_top;
        fade = ((uint32_t)0x80 - (uint32_t)timer) << 1;

        CALL(Janken_DrawTurnFrame, self, dst, fading, self->left, slide_y, fade);

        rest_top = turn ? self->lower_top : self->upper_top;
        half_height = self->card_height / 2;

        meet = (int32_t)(((uint32_t)300 - (uint32_t)half_height - (uint32_t)rest_top) * (uint32_t)slid);
        meet = meet / 128;

        CALL(Janken_DrawTurnFrame, self, dst, turn, self->left,
             (uint32_t)meet + (uint32_t)rest_top, 0x100);
    }
}

#define SELF(off) FIELD(int, self, off)
#define BOARD FIELD(uint8_t *, self, 0xc)
#define PRESSED(n) (uint8_t)CALL(Keys_IsPressed, BOARD + 0x410, n)
#define CLICKED(n) ((uint8_t)CALL_THIS(VIRTUAL(BOARD + 0x248, 0x2c), BOARD + 0x248) || PRESSED(n))
#define PLAY(msg) CALL(Janken_Send, self, msg)
#define MOVE_TO(x, y) CALL_THIS(AT_PointerGlide_StartIfKeysUsed, Pointer_Object, x, y)

static void draw_row(uint8_t *self, uint32_t dst)
{
    CALL(Janken_DrawBorders, self, dst);
    CALL(Janken_DrawReels, self, dst);
}

static void next_state(uint8_t *self)
{
    SELF(0xa8) = 0;
    SELF(0xa0)++;
}

static void draw_area(uint8_t *self, uint32_t dst)
{
    struct rect area = { SELF(0xec), SELF(0xf4), SELF(0xf0), SELF(0x100) };
    CALL(Janken_DrawHands, self, dst, &area);
}

/* the three-card shuffle screen: the reel spins, one is picked, they swap about, then the player guesses top or bottom */
GAME_FN(0x460640, THISCALL, void, Janken_Update, (uint8_t *self, uint32_t dst))
{
    int x, y;
    CALL_THIS(VIRTUAL(BOARD + 0x248, 4), BOARD + 0x248, &x, &y);
    int hover = x >= 0 && x < 800 && SELF(0xfc) <= y && y < SELF(0x100);

    switch (FIELD(uint32_t, self, 0xa0)) {
    case 0: {
        draw_row(self, dst);
        int speed = SELF(0xbc), their_scroll = SELF(0xac), my_scroll = SELF(0xb4);
        speed += (speed < 0x200) * 0x10;
        SELF(0xbc) = speed;
        SELF(0xb4) = my_scroll + speed;
        SELF(0xac) = their_scroll + speed;
        int timer = SELF(0xa8);
        SELF(0xa8) = timer + 1;
        if (timer == 0) PLAY(JANKEN_MSG_READY);
        if (SELF(0xa8) >= 0x20 && SELF(0xa4) > 0) {
            MOVE_TO(400, SELF(0xe4) / 2 + SELF(0xfc));
            SELF(0xc8) = -1;
            next_state(self);
        }
        break;
    }
    case 1: {
        if (SELF(0xa8) == 0) SELF(0xb0) = 0;
        SELF(0xa8) += SELF(0xa8) < 8;
        if (SELF(0xb0) == 0) SELF(0xc4) = hover ? (SELF(0xac) / 256 + x) / SELF(0xe0) : -1;
        draw_row(self, dst);
        int their_target = SELF(0xb0);
        if (their_target != 0) {
            int step = SELF(0xc0) + (SELF(0xc0) < 0x10);
            int from = SELF(0xac);
            SELF(0xc0) = step;
            int wanted = SELF(0xcc);
            SELF(0xac) = (from - their_target) * (0x10 - step) / (0x11 - step) + their_target;
            if (wanted >= 0) {
                int width = SELF(0xe0), at = SELF(0xb4) / 256 / width;
                SELF(0xc8) = at;
                if (at % 3 != wanted % 3)
                    do SELF(0xc8)++; while (SELF(0xc8) % 3 != wanted % 3);
                int target = SELF(0xc8) * width + width / 2 - 400;
                SELF(0xcc) = -1;
                SELF(0xa8) = 0;
                SELF(0xb8) = target << 8;
                SELF(0xa0)++;
            }
        } else {
            int speed = SELF(0xbc);
            SELF(0xbc) = hover ? speed - (speed > 0) * 0x10 : speed + (speed < 0x200) * 0x10;
            int round = SELF(0xe0) * 0x300;
            SELF(0xac) = (SELF(0xbc) + SELF(0xac)) % round + round;
            if (PRESSED(4) || PRESSED(3)) {
                if (SELF(0xc4) == -1) {
                    MOVE_TO(400, SELF(0xe4) / 2 + SELF(0xfc));
                } else {
                    int left = PRESSED(3);
                    int right = PRESSED(4);
                    int width = SELF(0xe0);
                    int at = width * (right - left + SELF(0xc4)) - SELF(0xac) / 256 + width / 2;
                    int top = SELF(0xe4) / 2 + SELF(0xfc);
                    if (at >= 0 && at < 800) MOVE_TO(at, top);
                }
            }
            if (hover && CLICKED(6)) {
                int target = SELF(0xc4) * SELF(0xe0) + SELF(0xe0) / 2 - 400;
                SELF(0xc0) = 0;
                SELF(0xb0) = target << 8;
                PLAY(JANKEN_MSG_HAND);
                CALL(Sound_Play, 0x10000000, 0);
            }
        }
        int round = SELF(0xe0) * 0x300;
        SELF(0xb4) = (SELF(0xb4) + 0x200) % round + round;
        break;
    }
    case 2: {
        int step = SELF(0xc0) + (SELF(0xc0) < 0x10), their_target = SELF(0xb0), from = SELF(0xac);
        SELF(0xc0) = step;
        SELF(0xac) = (from - their_target) * (0x10 - step) / (0x11 - step) + their_target;
        int timer = SELF(0xa8) + (SELF(0xa8) < 0x10), my_target = SELF(0xb8), from_y = SELF(0xb4);
        SELF(0xa8) = timer;
        SELF(0xb4) = (from_y - my_target) * (0x10 - timer) / (0x11 - timer) + my_target;
        draw_row(self, dst);
        if (SELF(0xa8) == 0x10) {
            SELF(0xa4) = 3;
            next_state(self);
        }
        break;
    }
    case 3:
        SELF(0xa8) += 0x10;
        draw_area(self, dst);
        draw_row(self, dst);
        if (SELF(0xa8) == 0) {
            SELF(0xc8) = -1;
            SELF(0xbc) = 0;
            SELF(0xa0) = 1;
            SELF(0xa8) = 0;
        }
        if (SELF(0xa8) == 0x100) {
            int other = SELF(0xc8), mine = SELF(0xc4);
            int turn = other > mine ? other - mine : 3 - (mine - other) % 3;
            next_state(self);
            SELF(0xd0) = turn % 3;
        }
        break;
    case 4:
        draw_area(self, dst);
        draw_row(self, dst);
        if (SELF(0xd0) == 0) {
            if (++SELF(0xa8) == 8) {
                SELF(0xa8) = -0x100;
                SELF(0xa0)--;
            }
        } else {
            int result = SELF(0xd0);
            if (++SELF(0xa8) == 0x20) next_state(self);
            if (SELF(0xa8) == 8) {
                int which = result == 1 ? SELF(0xc8) : SELF(0xc4);
                int card = (which % 3) * 5 + 0xd, index = card;
                uint32_t surface = picture(self + 0x10, &index);
                FIELD(uint8_t, surface, 0x7a) = 1;
                index = card;
                surface = picture(self + 0x10, &index);
                CALL(Surface_FadeRect, surface, 0xa0, 0);
            }
        }
        break;
    case 5:
        SELF(0xa8) += 0x10;
        draw_area(self, dst);
        CALL(Janken_DrawTurnChoice, self, dst);
        draw_row(self, dst);
        if (SELF(0xa8) >= 0x100) {
            if (SELF(0xd0) != 2) MOVE_TO(400, SELF(0xe4) / 2 + SELF(0xf4));
            next_state(self);
        }
        break;
    case 6:
        if (SELF(0xd0) != 2) {
            SELF(0xd8) = -1;
            if (SELF(0xec) <= x && x < SELF(0xf0)) {
                if (SELF(0xf4) <= y && y < SELF(0xf8)) SELF(0xd8) = GAME_VAR(int, ADDR(Duel_SetupSeat));
                if (SELF(0xfc) <= y && y < SELF(0x100)) SELF(0xd8) = GAME_VAR(int, ADDR(Duel_SetupSeat)) == 0;
            }
        }
        CALL(Janken_DrawTurnChoice, self, dst);
        draw_row(self, dst);
        if (SELF(0xd0) == 2) {
            if (SELF(0xd8) < 0) break;
        } else {
            if (PRESSED(1)) MOVE_TO(400, SELF(0xe4) / 2 + SELF(0xf4));
            else if (PRESSED(2)) MOVE_TO(400, SELF(0xe4) / 2 + SELF(0xfc));
            if (SELF(0xd8) < 0 || !CLICKED(6)) break;
            PLAY(JANKEN_MSG_TURN);
        }
        next_state(self);
        CALL(Sound_Play, 0x10000001, 0);
        break;
    case 7:
        SELF(0xa8) += 8;
        CALL(Janken_DrawTurnChoice, self, dst);
        draw_row(self, dst);
        if (SELF(0xa8) == 0x180) {
            PLAY(JANKEN_MSG_DONE);
        } else if (SELF(0xa8) > 0x180 && SELF(0xa4) >= 7) {
            GAME_VAR(int, ADDR(Duel_SetupOrder)) = SELF(0xd8);
            uint32_t screen = whole_screen(BOARD + 0x3a0);
            DRAW_PART(screen, dst, 0, 0, 0, 0);
            CALL(Transition_Start, BOARD + 0x38c, 0x2a, 0x10, 0, 0x100);
            CALL_THIS(VIRTUAL(FIELD(uint32_t, self, 4), 0), FIELD(uint32_t, self, 4), 3);
        }
        break;
    }

    if ((uint8_t)CALL(Janken_ReadNet, self)) return;
    uint32_t screen = whole_screen(BOARD + 0x3a0);
    DRAW_PART(screen, dst, 0, 0, 0, 0);
    screen = whole_screen(BOARD + 0x3b0);
    DRAW_PART(screen, dst, 0, 0, 0, 0);
    screen = whole_screen(BOARD + 0x3b0);
    CALL(Surface_FadeRect, screen, 0x80, 0);
    CALL(Transition_Start, BOARD + 0x38c, 0x2a, 0x10, 0, 0x100);
    CALL_THIS(VIRTUAL(FIELD(uint32_t, self, 4), 0), FIELD(uint32_t, self, 4), 4);
}

/* Acts on the message itself when not playing over the network. */
GAME_FN(0x461210, THISCALL, void, Janken_Send, (Janken *self, int32_t msg)) {
    if (CALL(Duel_IsNetGame) == 0) {
        if (msg == JANKEN_MSG_READY) {
            self->net_stage = 1;
        } else if (msg == JANKEN_MSG_HAND) {
            int32_t other = CALL(Random_Next, ADDR(Rand_Twister)) % 3;
            int32_t mine = self->pick;
            int32_t diff;
            self->other_requested = other;
            if (other > mine) diff = other - mine;
            else diff = 3 - ((mine - other) % 3);
            if (self->rounds != 0 && diff % 3 == 0) {
                self->other_requested = CALL(Random_Next, ADDR(Rand_Twister)) % 3;
            }
            self->rounds++;
            self->turn_choice = CALL(Random_Next, ADDR(Rand_Twister)) & 1;
        } else if (msg == JANKEN_MSG_DONE) {
            self->net_stage = 7;
        }
        return;
    }

    uint16_t buf[2];
    buf[0] = (uint16_t)msg;
    switch (msg) {
    case JANKEN_MSG_READY:
    case JANKEN_MSG_DONE:
        CALL(Net_SendPacket, buf, 2);
        break;
    case JANKEN_MSG_HAND:
        buf[1] = (uint16_t)(self->pick % 3);
        CALL(Net_SendPacket, buf, 4);
        break;
    case JANKEN_MSG_TURN:
        buf[1] = (uint16_t)self->turn_choice;
        CALL(Net_SendPacket, buf, 4);
        break;
    }
}

/* Applies one packet from the other player to the janken state. The returns keep whatever
 * the last helper left above the low byte of eax, so the expressions look odd on purpose. */
GAME_FN(0x461370, THISCALL, uint8_t, Janken_ReadNet, (Janken *self)) {
    uint16_t buf[16];
    uint32_t result, kind, value;

    result = CALL(Duel_IsNetGame);
    if (result == 0)
        return 1;
    if (self->net_done != 0)
        return (result & 0xffffff00u) | 1;
    result = CALL(NetPeer_HasBothPlayers);
    if (result == 0) {
        CALL(NetPeer_Disconnect);
        result = CALL(Net_SetLost);
        return result & 0xffffff00u;
    }
    result = CALL(Net_ReadPacket, buf);
    if (result == 0)
        return 1;
    kind = (uint32_t)buf[0] - JANKEN_MSG_READY;
    if (kind > 3)
        return (kind & 0xffffff00u) | 1;
    switch (kind) {
    case 0: /* JANKEN_MSG_READY */
        self->net_stage = 1;
        return 1;
    case 1: /* JANKEN_MSG_HAND */
        value = buf[1];
        self->other_requested = value % 3;
        return ((value / 3) & 0xffffff00u) | 1;
    case 2: /* JANKEN_MSG_TURN */
        value = buf[1];
        self->turn_choice = value;
        return (value & 0xffffff00u) | 1;
    default: /* JANKEN_MSG_DONE */
        self->net_stage = 7;
        self->net_done = 1;
        return 1;
    }
}
