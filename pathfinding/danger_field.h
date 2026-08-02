#ifndef DANGER_FIELD_H
#define DANGER_FIELD_H

#include "map.h"

#define DANGER_MAX_RADIUS  6
#define DANGER_COST_FACTOR 10.0f

typedef struct {
    int width;
    int height;
    float** values;
} DangerField;

// BFS propagates danger from TILE_DANGER sources
DangerField* danger_field_compute(GridMap* map);

float danger_field_get(DangerField* df, int x, int y);

void danger_field_destroy(DangerField* df);

#endif
