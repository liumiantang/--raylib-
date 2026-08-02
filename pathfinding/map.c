#include "map.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

GridMap* map_create(int w, int h) {
    if (w <= 0 || h <= 0) return NULL;
    GridMap* map = (GridMap*)malloc(sizeof(GridMap));
    if (!map) return NULL;
    map->width = w;
    map->height = h;
    map->data = (TileType**)malloc(h * sizeof(TileType*));
    if (!map->data) { free(map); return NULL; }
    for (int y = 0; y < h; y++) {
        map->data[y] = (TileType*)calloc(w, sizeof(TileType));
        if (!map->data[y]) {
            for (int i = 0; i < y; i++) free(map->data[i]);
            free(map->data); free(map);
            return NULL;
        }
    }
    return map;
}

void map_destroy(GridMap* map) {
    if (!map) return;
    for (int y = 0; y < map->height; y++)
        free(map->data[y]);
    free(map->data);
    free(map);
}

GridMap* map_load(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        fprintf(stderr, "[ERROR] map_load: cannot open '%s'\n", filename);
        return NULL;
    }

    int w, h;
    if (fscanf(f, "%d %d", &w, &h) != 2) {
        fprintf(stderr, "[ERROR] map_load: failed to read width/height\n");
        fclose(f);
        return NULL;
    }
    if (w <= 0 || h <= 0 || w > 1024 || h > 1024) {
        fprintf(stderr, "[ERROR] map_load: invalid map size %dx%d (must be 1..1024)\n", w, h);
        fclose(f);
        return NULL;
    }

    GridMap* map = map_create(w, h);
    if (!map) { fclose(f); return NULL; }

    int rows_read = 0;
    for (int y = 0; y < h; y++) {
        int cells_read = 0;
        for (int x = 0; x < w; x++) {
            int val;
            if (fscanf(f, "%d", &val) != 1) {
                fprintf(stderr, "[ERROR] map_load: not enough data (expected %dx%d, got %d rows)\n",
                        w, h, rows_read);
                map_destroy(map);
                fclose(f);
                return NULL;
            }
            cells_read++;
            if (val >= TILE_EMPTY && val <= TILE_DANGER)
                map->data[y][x] = (TileType)val;
            else
                map->data[y][x] = TILE_EMPTY;
        }
        rows_read++;
    }
    fclose(f);

    if (rows_read != h) {
        fprintf(stderr, "[ERROR] map_load: expected %d rows, got %d\n", h, rows_read);
        map_destroy(map);
        return NULL;
    }

    printf("[INFO] map_load: loaded %dx%d map from '%s'\n", w, h, filename);
    return map;
}

int map_save(GridMap* map, const char* filename) {
    if (!map || !filename) return 0;
    FILE* f = fopen(filename, "w");
    if (!f) return 0;

    fprintf(f, "%d %d\n", map->width, map->height);
    for (int y = 0; y < map->height; y++) {
        for (int x = 0; x < map->width; x++) {
            fprintf(f, "%d", map->data[y][x]);
            if (x < map->width - 1) fprintf(f, " ");
        }
        fprintf(f, "\n");
    }
    fclose(f);
    return 1;
}

int map_in_bounds(GridMap* map, int x, int y) {
    return map && x >= 0 && x < map->width && y >= 0 && y < map->height;
}

int map_is_walkable(GridMap* map, int x, int y) {
    if (!map_in_bounds(map, x, y)) return 0;
    return map->data[y][x] != TILE_WALL;
}

float map_get_cost(GridMap* map, int x, int y) {
    if (!map_in_bounds(map, x, y)) return 99999.0f;
    if (map->data[y][x] == TILE_WALL) return 99999.0f;
    return 1.0f;
}

int map_get_neighbors(GridMap* map, int x, int y, Point neighbors[4]) {
    int count = 0;
    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        if (map_is_walkable(map, nx, ny)) {
            neighbors[count].x = nx;
            neighbors[count].y = ny;
            count++;
        }
    }
    return count;
}

void map_set_tile(GridMap* map, int x, int y, TileType type) {
    if (map_in_bounds(map, x, y))
        map->data[y][x] = type;
}

TileType map_get_tile(GridMap* map, int x, int y) {
    if (map_in_bounds(map, x, y))
        return map->data[y][x];
    return TILE_WALL;
}
