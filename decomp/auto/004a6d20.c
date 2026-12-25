#include "../types/rect_list.h"

typedef struct Rect {
    int32_t left, top, right, bottom;
} Rect;

static inline Rect *RectAt(uint8_t *data, uint32_t stride, uint32_t i) {
    return (Rect *)(data + stride * i);
}

static inline uint32_t *AreaAt(uint8_t *data, uint32_t stride, uint32_t i) {
    return (uint32_t *)(data + stride * i);
}

/* When full, joins the two rectangles that grow the least. */
GAME_FN(0x4a6d20, THISCALL, void, RectList_Add,
        (RectList *self, int32_t left, int32_t top, int32_t right, int32_t bottom, int32_t max_count)) {
    uint32_t best_i = ORIG_STACK(uint32_t, 0x1c);
    uint32_t best_area = ORIG_STACK(uint32_t, 0x20);
    uint32_t best_bottom = ORIG_STACK(uint32_t, 0x24);
    uint32_t best_right = ORIG_STACK(uint32_t, 0x28);
    uint32_t best_top = ORIG_STACK(uint32_t, 0x2c);
    uint32_t best_left = ORIG_STACK(uint32_t, 0x30);
    uint32_t best_j = ORIG_STACK(uint32_t, 0x34);

    if ((int32_t)self->merge_count < max_count) {
        uint32_t size = (uint32_t)max_count + 1;
        CALL(RectArray_Resize, &self->work, size);
        CALL(ScoreArray_Resize, &self->scores, size);
        self->merge_count = max_count;
    }

    int32_t count = self->count;
    WIN32(SetRect, RectAt(self->work.data, self->work.stride, count), left, top, right, bottom);
    uint32_t area = ((uint32_t)right - (uint32_t)left) * ((uint32_t)bottom - (uint32_t)top);
    *AreaAt(self->scores.data, self->scores.stride, count) = area;

    if (count != max_count) {
        self->count = self->count + 1;
        return;
    }

    int32_t best_cost = 0x7fffffff;
    if (count > 0) {
        uint32_t area_stride = self->scores.stride;
        uint8_t *areas = (uint8_t *)self->scores.data;
        uint32_t rect_stride = self->work.stride;
        uint8_t *rects = (uint8_t *)self->work.data;
        for (int32_t i = 0; i < count; i++) {
            for (int32_t j = i + 1; j < count + 1; j++) {
                Rect *a = RectAt(rects, rect_stride, i);
                Rect *b = RectAt(rects, rect_stride, j);
                uint32_t area_a = *AreaAt(areas, area_stride, i);
                uint32_t area_b = *AreaAt(areas, area_stride, j);
                uint32_t min_left = a->left < b->left ? a->left : b->left;
                uint32_t min_top = a->top < b->top ? a->top : b->top;
                uint32_t max_right = a->right <= b->right ? b->right : a->right;
                uint32_t max_bottom = a->bottom <= b->bottom ? b->bottom : a->bottom;
                uint32_t joined = (max_bottom - min_top) * (max_right - min_left);
                int32_t cost = joined - area_b - area_a;

                if (cost < best_cost) {
                    best_cost = cost;
                    best_area = joined;
                    best_i = i;
                    best_j = j;
                    best_left = min_left;
                    best_top = min_top;
                    best_right = max_right;
                    best_bottom = max_bottom;
                }
            }
        }
    }

    uint32_t area_stride = self->scores.stride;
    uint8_t *areas = (uint8_t *)self->scores.data;
    uint32_t rect_stride = self->work.stride;
    uint8_t *rects = (uint8_t *)self->work.data;
    *AreaAt(areas, area_stride, best_i) = best_area;
    WIN32(SetRect, RectAt(rects, rect_stride, best_i), best_left, best_top, best_right, best_bottom);

    if (best_j != (uint32_t)count) {
        area_stride = self->scores.stride;
        areas = (uint8_t *)self->scores.data;
        *AreaAt(areas, area_stride, best_j) = *AreaAt(areas, area_stride, count);

        rect_stride = self->work.stride;
        rects = (uint8_t *)self->work.data;
        Rect *last = RectAt(rects, rect_stride, count);
        Rect *to = RectAt(rects, rect_stride, best_j);
        to->left = last->left;
        to->top = last->top;
        to->right = last->right;
        to->bottom = last->bottom;
    }
}
