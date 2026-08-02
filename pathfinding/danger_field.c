#include "danger_field.h"
#include <stdlib.h>
#include <string.h>

typedef struct { int x, y, dist; } QNode;

DangerField* danger_field_compute(GridMap* map) {
    DangerField* df = (DangerField*)malloc(sizeof(DangerField));
    if (!df) return NULL;
    df->width  = map->width;
    df->height = map->height;

    df->values = (float**)malloc(map->height * sizeof(float*));
    if (!df->values) { free(df); return NULL; }
    for (int y = 0; y < map->height; y++) {
        df->values[y] = (float*)calloc(map->width, sizeof(float));
        if (!df->values[y]) {
            for (int i = 0; i < y; i++) free(df->values[i]);
            free(df->values); free(df); return NULL;
        }
    }

    int max_q = map->width * map->height;
    QNode* queue = (QNode*)malloc(max_q * sizeof(QNode));
    int*   visited = (int*)calloc(max_q, sizeof(int));
    if (!queue || !visited) {
        free(queue); free(visited); danger_field_destroy(df); return NULL;
    }
    int qhead = 0, qtail = 0;

    // Seed: all TILE_DANGER cells
    for (int y = 0; y < map->height; y++) {
        for (int x = 0; x < map->width; x++) {
            if (map_get_tile(map, x, y) == TILE_DANGER) {
                int idx = y * map->width + x;
                visited[idx] = 1;
                df->values[y][x] = 1.0f;
                queue[qtail].x = x; queue[qtail].y = y;
                queue[qtail].dist = 0;
                qtail++;
            }
        }
    }

    if (qtail == 0) { free(visited); free(queue); return df; }

    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};

    while (qhead < qtail) {
        QNode cur = queue[qhead++];
        int nd = cur.dist + 1;
        if (nd > DANGER_MAX_RADIUS) continue;

        float val = 1.0f - (float)nd / DANGER_MAX_RADIUS;
        if (val <= 0.0f) continue;

        for (int i = 0; i < 4; i++) {
            int nx = cur.x + dx[i], ny = cur.y + dy[i];
            if (!map_in_bounds(map, nx, ny)) continue;
            if (map_get_tile(map, nx, ny) == TILE_WALL) continue;

            int nidx = ny * map->width + nx;
            if (visited[nidx]) continue;
            visited[nidx] = 1;

            if (val > df->values[ny][nx])
                df->values[ny][nx] = val;

            queue[qtail].x = nx; queue[qtail].y = ny;
            queue[qtail].dist = nd;
            qtail++;
        }
    }

    free(visited); free(queue);
    return df;
}

float danger_field_get(DangerField* df, int x, int y) {
    if (!df || x < 0 || x >= df->width || y < 0 || y >= df->height)
        return 0.0f;
    return df->values[y][x];
}

void danger_field_destroy(DangerField* df) {
    if (!df) return;
    for (int y = 0; y < df->height; y++) free(df->values[y]);
    free(df->values);
    free(df);
}
