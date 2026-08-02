#ifndef MAP_H
#define MAP_H

typedef enum {
    TILE_EMPTY = 0,
    TILE_WALL = 1,
    TILE_EXIT = 2,
    TILE_DANGER = 3
} TileType;

typedef struct {
    int width;
    int height;
    TileType** data;
} GridMap;

typedef struct {
    int x;
    int y;
} Point;

GridMap* map_create(int w, int h);
void map_destroy(GridMap* map);
GridMap* map_load(const char* filename);
int map_save(GridMap* map, const char* filename);
int map_is_walkable(GridMap* map, int x, int y);
float map_get_cost(GridMap* map, int x, int y);
int map_get_neighbors(GridMap* map, int x, int y, Point neighbors[4]);
void map_set_tile(GridMap* map, int x, int y, TileType type);
TileType map_get_tile(GridMap* map, int x, int y);
int map_in_bounds(GridMap* map, int x, int y);

#endif
