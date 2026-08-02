#include "dfs.h"
#include <stdlib.h>
#include <string.h>

typedef struct {
    int* data;
    int top;
    int capacity;
} IntStack;

static IntStack* stack_create(int cap) {
    IntStack* s = (IntStack*)malloc(sizeof(IntStack));
    if (!s) return NULL;
    s->data = (int*)malloc(cap * sizeof(int));
    if (!s->data) { free(s); return NULL; }
    s->top = 0;
    s->capacity = cap;
    return s;
}

static void stack_destroy(IntStack* s) {
    if (!s) return;
    free(s->data);
    free(s);
}

static void stack_push(IntStack* s, int val) {
    if (s->top < s->capacity)
        s->data[s->top++] = val;
}

static int stack_pop(IntStack* s) {
    if (s->top <= 0) return -1;
    return s->data[--s->top];
}

static int stack_empty(IntStack* s) {
    return s->top <= 0;
}

int dfs_search(GridMap* map, Point start, Point end,
               int* visited, int* visited_count) {
    int cells = map->width * map->height;
    char* seen = (char*)calloc(cells, 1);
    if (!seen) return 0;

    IntStack* stack = stack_create(cells);
    if (!stack) { free(seen); return 0; }

    *visited_count = 0;
    int start_idx = start.y * map->width + start.x;
    int end_idx   = end.y   * map->width + end.x;

    stack_push(stack, start_idx);
    seen[start_idx] = 1;

    int reachable = 0;

    while (!stack_empty(stack)) {
        int cur = stack_pop(stack);
        int cx = cur % map->width;
        int cy = cur / map->width;

        // Record every visited node (don't break early --
        // explore the entire connected component so the
        // node count is comparable with A* explored-nodes)
        if (*visited_count < DFS_MAX_VISITED)
            visited[(*visited_count)++] = cur;

        if (cur == end_idx)
            reachable = 1;   // note reachability but keep going

        // Push neighbors (reverse order for left/up priority)
        Point neighbors[4];
        int ncount = map_get_neighbors(map, cx, cy, neighbors);
        for (int i = ncount - 1; i >= 0; i--) {
            int nidx = neighbors[i].y * map->width + neighbors[i].x;
            if (!seen[nidx]) {
                seen[nidx] = 1;
                stack_push(stack, nidx);
            }
        }
    }

    stack_destroy(stack);
    free(seen);
    return reachable;
}
