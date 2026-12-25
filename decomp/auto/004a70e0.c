#include "../types/rect_list.h"

typedef struct Rect {
    int32_t left;   /* 0x00 */
    int32_t top;    /* 0x04 */
    int32_t right;  /* 0x08 */
    int32_t bottom; /* 0x0c */
} Rect;

/* a std::vector<RECT>, its pointers as plain words */
typedef struct RectVector {
    uint8_t alloc;
    uint8_t pad[3];
    uint32_t first, last, end;
} RectVector;
_Static_assert(sizeof(RectVector) == sizeof(Vector), "RectVector");

static void make_rect(Rect *r, int32_t left, int32_t top, int32_t right, int32_t bottom) {
    WIN32(SetRect, r, left, top, right, bottom);
}

static void append_rect(RectVector *v, void *elem) {
    CALL(Vector_InsertRectRefs, v, v->last, 1, elem);
}

/* appends to pieces what's left of rect with the hole taken out of it, piece is scratch */
static void cut_out(RectVector *pieces, Rect *piece, Rect *rect, int32_t hole_left, int32_t hole_top,
                   int32_t hole_right, int32_t hole_bottom) {
    int32_t left = rect->left, top = rect->top, right = rect->right, bottom = rect->bottom;

    if (hole_bottom <= top) {
        append_rect(pieces, rect);
        return;
    }
    if (bottom < hole_top) {
        append_rect(pieces, rect);
        return;
    }
    if (hole_right <= left) {
        append_rect(pieces, rect);
        return;
    }
    if (right < hole_left) {
        append_rect(pieces, rect);
        return;
    }

    /* what's left goes to up to four pieces around the hole */
    if (hole_left > left)
        goto sides;
    if (hole_top > top)
        goto below_top;
    if (right > hole_right)
        goto sides;
    if (bottom <= hole_bottom)
        return;

    sides:
    if (hole_top > top)
        goto below_top;
    if (bottom > hole_bottom)
        goto sides_to_hole;

    if (left < hole_left) {
        make_rect(piece, left, top, hole_left, bottom);
        append_rect(pieces, piece);
    }
    if (hole_right < right) {
        make_rect(piece, hole_right, top, right, bottom);
        append_rect(pieces, piece);
    }
    return;

    sides_to_hole:
    if (left < hole_left) {
        make_rect(piece, left, top, hole_left, hole_bottom);
        append_rect(pieces, piece);
    }
    if (hole_right < right) {
        make_rect(piece, hole_right, top, right, hole_bottom);
        append_rect(pieces, piece);
    }
    make_rect(piece, left, hole_bottom, right, bottom);
    append_rect(pieces, piece);
    return;

    below_top:
    make_rect(piece, left, top, right, hole_top);
    append_rect(pieces, piece);

    if (bottom > hole_bottom)
        goto below_top_to_hole;

    if (hole_right < right) {
        make_rect(piece, hole_right, hole_top, right, bottom);
        append_rect(pieces, piece);
        return;
    }
    if (left < hole_left) {
        make_rect(piece, left, hole_top, hole_left, bottom);
        append_rect(pieces, piece);
    }
    return;

    below_top_to_hole:
    if (left < hole_left) {
        make_rect(piece, left, hole_top, hole_left, hole_bottom);
        append_rect(pieces, piece);
    }
    if (hole_right < right) {
        make_rect(piece, hole_right, hole_top, right, hole_bottom);
        append_rect(pieces, piece);
    }
    make_rect(piece, left, hole_bottom, right, bottom);
    append_rect(pieces, piece);
}

/* joins pairs whose bounding box is no bigger than the two together */
static void merge_close(RectList *self, uint32_t rects, uint32_t stride) {
    uint32_t scores = (uint32_t)self->scores.data;
    uint32_t score_stride = self->scores.stride;
    int32_t count = (int32_t)self->count;

    for (int32_t i = 0; i < count - 1; i++) {
        int32_t j = i + 1;
        int32_t last = count - 1;

        while (j < count) {
            Rect *a = (Rect *)(rects + stride * (uint32_t)i);
            Rect *b = (Rect *)(rects + stride * (uint32_t)j);
            int32_t score_i = *(int32_t *)(scores + score_stride * (uint32_t)i);
            int32_t score_j = *(int32_t *)(scores + score_stride * (uint32_t)j);

            int32_t a_left = a->left, a_top = a->top, a_right = a->right, a_bottom = a->bottom;
            int32_t b_left = b->left, b_top = b->top, b_right = b->right, b_bottom = b->bottom;

            int32_t left = (a_left < b_left) ? a_left : b_left;
            int32_t top = (a_top < b_top) ? a_top : b_top;
            int32_t right = (a_right > b_right) ? a_right : b_right;
            int32_t bottom = (a_bottom > b_bottom) ? a_bottom : b_bottom;

            uint32_t area = ((uint32_t)bottom - (uint32_t)top) *
                            ((uint32_t)right - (uint32_t)left);
            uint32_t grown = area - (uint32_t)score_j - (uint32_t)score_i;

            if ((int32_t)grown <= 0) {
                *(uint32_t *)(scores + score_stride * (uint32_t)i) = area;
                make_rect(a, left, top, right, bottom);

                /* the last one takes j's place */
                if (j != last) {
                    Rect *moved = (Rect *)(rects + stride * (uint32_t)last);
                    *(uint32_t *)(scores + score_stride * (uint32_t)j) =
                        *(uint32_t *)(scores + score_stride * (uint32_t)last);
                    b->left = moved->left;
                    b->top = moved->top;
                    b->right = moved->right;
                    b->bottom = moved->bottom;
                }

                count--;
                last--;
            } else {
                j++;
            }
        }
    }

    self->count = (uint32_t)count;
}

/* makes room for count rectangles and their scores */
static void reserve(RectList *self, int32_t count) {
    int32_t room = count + 1;
    uint32_t buffer;
    uint32_t score_buffer;

    self->work.prev = 0;
    self->work.next = 0;

    buffer = CALL(Mem_Alloc, (uint32_t)room << 4);
    CALL(SharedBuffer_Release, &self->work);

    if (buffer != 0) {
        self->work.data = (void *)buffer;
        self->work.stride = 0x10;
        self->work.prev = &self->work;
        self->work.next = &self->work;
        self->work.count = (uint32_t)room;
    }

    self->scores.prev = 0;
    self->scores.next = 0;

    score_buffer = CALL(Mem_Alloc, (uint32_t)room << 2);
    CALL(SharedBuffer_Release, &self->scores);

    if (score_buffer != 0) {
        self->scores.data = (void *)score_buffer;
        self->scores.stride = 4;
        self->scores.prev = &self->scores;
        self->scores.next = &self->scores;
        self->scores.count = (uint32_t)room;
    }

    self->merge_count = (uint32_t)count;
}

/* std::vector<RECT>::size */
#define RECT_COUNT(v) ((v).first == 0 ? 0 : (int32_t)((v).last - (v).first) >> 4)

/* std::vector<RECT>::operator=, a macro so that it stays written out */
#define ASSIGN_RECTS(to, from)                                                                      \
do {                                                                                                \
    int32_t from_count = RECT_COUNT((from));                                                            \
    int32_t to_count = RECT_COUNT((to));                                                              \
    if ((uint32_t)from_count > (uint32_t)to_count) {                                                      \
        uint32_t size = CALL(Vector_CountRefs, &(from));                                           \
        uint32_t capacity = CALL(Vector_CountRectRefs, &(to));                                          \
        if (size > capacity) {                                                                         \
            uint32_t buffer;                                                                        \
            int32_t wanted;                                                                             \
            uint32_t tail;                                                                        \
            CALL_THIS(AT_Vector8_DestroyNothing, &(to), (to).first, (to).last);                     \
            CALL(Mem_Free, (to).first);                                                             \
            wanted = (int32_t)CALL(Vector_CountRefs, &(from));                                          \
            if (wanted < 0)                                                                             \
                wanted = 0;                                                                             \
            buffer = CALL(Mem_Alloc, (uint32_t)wanted << 4);                                            \
            (to).first = buffer;                                                                    \
            tail = CALL_THIS(AT_Vector_CopyRectRefs, &(to), (from).first, (from).last, buffer);   \
            (to).last = tail;                                                                     \
            (to).end = tail;                                                                      \
        } else {                                                                                    \
            uint32_t old_size = CALL(Vector_CountRefs, &(to));                                         \
            uint32_t bytes = old_size << 4;                                                            \
            uint32_t copied;                                                                        \
            CALL(Vector_CopyRects, (from).first, (from).first + bytes, (to).first);                 \
            CALL_THIS(AT_Vector_CopyRectRefs, &(to), (from).first + bytes, (from).last, (to).last); \
            copied = CALL(Vector_CountRefs, &(from));                                               \
            (to).last = (to).first + (copied << 4);                                                 \
        }                                                                                           \
    } else {                                                                                        \
        if ((from).first != (from).last) {                                                          \
            uint32_t s = (from).first;                                                              \
            uint32_t d = (to).first;                                                                \
            do {                                                                                    \
                ((Rect *)d)->left = ((Rect *)s)->left;                                              \
                ((Rect *)d)->top = ((Rect *)s)->top;                                                \
                ((Rect *)d)->right = ((Rect *)s)->right;                                            \
                ((Rect *)d)->bottom = ((Rect *)s)->bottom;                                          \
                s += 0x10;                                                                          \
                d += 0x10;                                                                          \
            } while (s != (from).last);                                                             \
        }                                                                                           \
        if ((from).first == 0) {                                                                    \
            (to).last = (to).first;                                                                 \
        } else {                                                                                    \
            uint32_t length = (uint32_t)(((int32_t)((from).last - (from).first)) >> 4);                 \
            (to).last = (to).first + (length << 4);                                                     \
        }                                                                                           \
    }                                                                                               \
} while (0)

/* Merges close rectangles, cuts the ones in rects (SharedRefs to RECT) out of them and rebuilds the list from the rest */
GAME_FN(0x4a70e0, THISCALL, void, RectList_Merge, (RectList *self)) {
    uint32_t rects = (uint32_t)self->work.data;
    uint32_t stride = self->work.stride;
    merge_close(self, rects, stride);

    uint32_t first = (uint32_t)self->rects.first;
    if (first == 0)
        return;
    uint32_t last = (uint32_t)self->rects.last;
    int32_t holes = ((int32_t)(last - first)) >> 4;
    if (holes <= 0)
        return;

    uint8_t allocator = ORIG_STACK(uint8_t, 0x4b);
    RectVector kept;
    Rect piece;

    kept.alloc = allocator;
    kept.pad[0] = ORIG_STACK(uint8_t, 0x39);
    kept.pad[1] = ORIG_STACK(uint8_t, 0x3a);
    kept.pad[2] = ORIG_STACK(uint8_t, 0x3b);
    kept.first = 0;
    kept.last = 0;
    kept.end = 0;

    int32_t merged = (int32_t)self->count;
    for (int32_t k = 0; k < merged; k++)
        append_rect(&kept, (void *)(rects + stride * (uint32_t)k));

    int32_t remaining = holes;
    uint32_t hole_offset = 0;

    do {
        uint32_t refs = (uint32_t)self->rects.first;
        uint32_t ref = refs + hole_offset;
        Rect *hole = (Rect *)((SharedRef *)ref)->obj;

        int32_t hole_left = hole->left;
        int32_t hole_top = hole->top;
        int32_t hole_right = hole->right;
        int32_t hole_bottom = hole->bottom;

        RectVector pieces;
        uint32_t offset = 0;
        uint32_t k = 0;

        pieces.alloc = allocator;
        pieces.pad[0] = ORIG_STACK(uint8_t, 0x25);
        pieces.pad[1] = ORIG_STACK(uint8_t, 0x26);
        pieces.pad[2] = ORIG_STACK(uint8_t, 0x27);
        pieces.first = 0;
        pieces.last = 0;
        pieces.end = 0;

        while (kept.first != 0) {
            uint32_t base = kept.first;
            if (k >= (uint32_t)((int32_t)(kept.last - base) >> 4))
                break;
            cut_out(&pieces, &piece, (Rect *)(base + offset), hole_left, hole_top, hole_right, hole_bottom);
            k++;
            offset += 0x10;
        }

        ASSIGN_RECTS(kept, pieces);

        CALL(Mem_Free, pieces.first);
        pieces.first = 0;
        pieces.last = 0;
        pieces.end = 0;

        hole_offset += 0x10;
        remaining--;
    } while (remaining != 0);

    int32_t total = RECT_COUNT(kept);

    self->count = 0;

    uint32_t begin = (uint32_t)self->rects.first;
    uint32_t end = (uint32_t)self->rects.last;

    for (uint32_t cur = begin; cur != end; cur += 0x10)
        VCALL(cur, 0, 0);

    self->rects.last = (uint8_t *)begin;

    if ((int32_t)self->merge_count < total)
        reserve(self, total);

    if (total > 0) {
        uint32_t base = kept.first;
        uint32_t at = 0;
        int32_t left_to_add = total;

        do {
            Rect *rect = (Rect *)(base + at);
            int32_t left = rect->left, top = rect->top, right = rect->right, bottom = rect->bottom;

            CALL(RectList_Add, self, left, top, right, bottom, total);

            at += 0x10;
            left_to_add--;
        } while (left_to_add != 0);
    }

    CALL(Mem_Free, kept.first);
}
