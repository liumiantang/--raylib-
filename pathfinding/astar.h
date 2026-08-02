#ifndef ASTAR_H
#define ASTAR_H

#include "map.h"
#include "danger_field.h"

// Path node (linked list for resulting path)
typedef struct PathNode {
    Point pos;
    struct PathNode* next;
} PathNode, *PathList;

// A* search result
typedef struct {
    PathList path;
    int path_length;
    int nodes_explored;
    int path_cost;
} AStarResult;

// Find shortest path with optional danger avoidance.
// danger==NULL or alpha==0.0 → classic A* shortest path.
AStarResult astar_find_path(GridMap* map, DangerField* danger,
                             Point start, Point end, float alpha);

void path_destroy(PathList path);

#endif
