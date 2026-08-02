#ifndef DFS_H
#define DFS_H

#include "map.h"

// Maximum nodes DFS can visit
#define DFS_MAX_VISITED 4096

// Run DFS from start, mark visited nodes.
// If end is reachable, returns 1; otherwise 0.
// visited array is filled with visited node indices (y*width + x).
int dfs_search(GridMap* map, Point start, Point end, 
               int* visited, int* visited_count);

#endif
