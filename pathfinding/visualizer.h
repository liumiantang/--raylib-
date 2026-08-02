#ifndef VISUALIZER_H
#define VISUALIZER_H

#include "map.h"
#include "astar.h"
#include "danger_field.h"

typedef struct {
    int   cell_size;
    int   offset_x, offset_y;
    int   show_dfs, show_astar;
    float alpha;
    int   draw_mode;
    int   show_danger;

    // ── Status panel live data ──
    int   dfs_nodes;        // DFS visited count
    int   astar_nodes;      // A* explored nodes
    float plan_time_ms;     // last A* planning time
    int   no_path;          // 1 = no feasible path
} Visualizer;

void viz_init(int screen_w, int screen_h);

void viz_render(GridMap* map, DangerField* danger, PathList path,
                Point start, Point end, Visualizer* viz,
                int* dfs_visited, int dfs_count,
                int* astar_visited, int astar_count);

int viz_handle_input(GridMap* map, DangerField* danger,
                     Point* start, Point* end, Visualizer* viz,
                     int* need_replan, int* need_danger_recalc,
                     int* run_dfs);

void viz_close(void);

#endif
