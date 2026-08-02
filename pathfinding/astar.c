#include "astar.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    int x, y;
    float g, h, f;
    int parent_idx;
    int in_open, in_closed;
} AStarNode;

typedef struct {
    AStarNode* nodes;
    int width;
} NodePool;

static NodePool* pool_create(GridMap* map) {
    NodePool* p = (NodePool*)malloc(sizeof(NodePool));
    if (!p) return NULL;
    int count = map->width * map->height;
    p->nodes = (AStarNode*)calloc(count, sizeof(AStarNode));
    p->width = map->width;
    if (!p->nodes) { free(p); return NULL; }
    for (int y = 0; y < map->height; y++) {
        for (int x = 0; x < map->width; x++) {
            int idx = y * map->width + x;
            p->nodes[idx].x = x; p->nodes[idx].y = y;
            p->nodes[idx].in_open = 0; p->nodes[idx].in_closed = 0;
            p->nodes[idx].parent_idx = -1;
        }
    }
    return p;
}

static void pool_destroy(NodePool* p) {
    if (!p) return;
    free(p->nodes); free(p);
}

static AStarNode* pool_get(NodePool* p, int x, int y) {
    return &p->nodes[y * p->width + x];
}

static int find_best_open(NodePool* pool, int count) {
    int best = -1;
    float best_f = 999999.0f;
    for (int i = 0; i < count; i++) {
        if (pool->nodes[i].in_open && pool->nodes[i].f < best_f) {
            best_f = pool->nodes[i].f;
            best = i;
        }
    }
    return best;  
}

static float manhattan(int x1, int y1, int x2, int y2) {
    return (float)(abs(x1 - x2) + abs(y1 - y2));
}

AStarResult astar_find_path(GridMap* map, DangerField* danger,
                             Point start, Point end, float alpha) {
    AStarResult result = {NULL, 0, 0, 0};
    int total_cells = map->width * map->height;

    NodePool* pool = pool_create(map);
    if (!pool) return result;

    AStarNode* start_node = pool_get(pool, start.x, start.y);
    start_node->g = 0;
    start_node->h = manhattan(start.x, start.y, end.x, end.y);
    start_node->f = start_node->h;
    start_node->in_open = 1;
    start_node->parent_idx = -1;

    int nodes_explored = 0;
    float danger_scale = DANGER_COST_FACTOR * alpha;

    while (1) {
        int cur_idx = find_best_open(pool, total_cells);
        if (cur_idx < 0) { pool_destroy(pool); return result; }

        AStarNode* cur = &pool->nodes[cur_idx];
        cur->in_open = 0;
        cur->in_closed = 1;
        nodes_explored++;

        if (cur->x == end.x && cur->y == end.y) {
            PathList head = NULL;
            int path_len = 0, idx = cur_idx;
            while (idx >= 0) {
                PathNode* node = (PathNode*)malloc(sizeof(PathNode));
                if (!node) break;
                node->pos.x = pool->nodes[idx].x;
                node->pos.y = pool->nodes[idx].y;
                node->next = head;
                head = node; path_len++;
                idx = pool->nodes[idx].parent_idx;
            }
            result.path = head;
            result.path_length = path_len;
            result.nodes_explored = nodes_explored;
            result.path_cost = (int)cur->g;
            pool_destroy(pool);
            return result;
        }

        Point neighbors[4];
        int ncount = map_get_neighbors(map, cur->x, cur->y, neighbors);
        for (int i = 0; i < ncount; i++) {
            AStarNode* nb = pool_get(pool, neighbors[i].x, neighbors[i].y);
            if (nb->in_closed) continue;

            float move_cost = map_get_cost(map, neighbors[i].x, neighbors[i].y);

            // === YOUR INNOVATION: danger-aware cost ===
            if (danger && danger_scale > 0.0f) {
                float dval = danger_field_get(danger, neighbors[i].x, neighbors[i].y);
                move_cost += danger_scale * dval;
            }

            float tent_g = cur->g + move_cost;
            if (!nb->in_open || tent_g < nb->g) {
                nb->parent_idx = cur_idx;
                nb->g = tent_g;
                nb->h = manhattan(nb->x, nb->y, end.x, end.y);
                nb->f = nb->g + nb->h;
                if (!nb->in_open) nb->in_open = 1;
            }
        }
    }
}

void path_destroy(PathList path) {
    while (path) {
        PathNode* tmp = path;
        path = path->next;
        free(tmp);
    }
}
