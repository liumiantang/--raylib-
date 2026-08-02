#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "map.h"
#include "dfs.h"
#include "astar.h"
#include "visualizer.h"
#include "danger_field.h"

#define SCREEN_W 1280
#define SCREEN_H 900

int main(void) {
    GridMap* map = map_load("maps/map1.txt");
    if (!map) {
        // Fallback: create default map
        map = map_create(12, 12);
        if (!map) {
            fprintf(stderr, "FATAL: cannot create default map\n");
            return 1;
        }
        for (int x = 3; x <= 8; x++) map_set_tile(map, x, 4, TILE_WALL);
        for (int y = 5; y <= 8; y++) map_set_tile(map, 7, y, TILE_WALL);
        map_set_tile(map, 10, 10, TILE_EXIT);
        printf("[WARN] Using fallback 12x12 default map\n");
    }

    Point start = {1, 1}, end = {10, 10};
    for (int y = 0; y < map->height; y++)
        for (int x = 0; x < map->width; x++)
            if (map_get_tile(map, x, y) == TILE_EXIT)
                { end.x = x; end.y = y; }

    DangerField* danger = danger_field_compute(map);

    Visualizer viz;
    int max_dim = (map->width > map->height) ? map->width : map->height;
    viz.cell_size  = (SCREEN_H - 120) / max_dim;
    if (viz.cell_size > 56) viz.cell_size = 56;
    if (viz.cell_size < 16) viz.cell_size = 16;
    viz.offset_x   = (SCREEN_W  - map->width  * viz.cell_size) / 2;
    viz.offset_y   = (SCREEN_H - map->height * viz.cell_size) / 2;
    viz.show_dfs   = 0;
    viz.show_astar = 0;
    viz.alpha      = 0.3f;
    viz.draw_mode  = 0;
    viz.show_danger = 1;
    viz.dfs_nodes   = 0;
    viz.astar_nodes = 0;
    viz.plan_time_ms = -1.0f;
    viz.no_path     = 0;

    PathList current_path = NULL;
    int need_replan  = 1;
    int need_danger_recalc = 0;
    int run_dfs      = 0;

    int dfs_visited[DFS_MAX_VISITED], dfs_count = 0, dfs_reachable = 0;

    viz_init(SCREEN_W, SCREEN_H);

    while (!WindowShouldClose()) {
        need_danger_recalc = 0;
        viz_handle_input(map, danger, &start, &end, &viz,
                         &need_replan, &need_danger_recalc, &run_dfs);

        if (need_danger_recalc) {
            DangerField* new_df = danger_field_compute(map);
            if (new_df) { danger_field_destroy(danger); danger = new_df; }
        }

        if (run_dfs) {
            viz.show_dfs = 1;
            dfs_count = 0;
            dfs_reachable = dfs_search(map, start, end, dfs_visited, &dfs_count);
            viz.dfs_nodes = dfs_count;
            printf("DFS: visited %d nodes, reachable=%d\n", dfs_count, dfs_reachable);
            run_dfs = 0;
        }

        if (need_replan) {
            if (current_path) { path_destroy(current_path); current_path = NULL; }

            // Connectivity check
            int temp_v[DFS_MAX_VISITED], tc = 0;
            int reachable = dfs_search(map, start, end, temp_v, &tc);
            viz.dfs_nodes = tc;

            if (!reachable) {
                viz.no_path = 1;
                viz.plan_time_ms = -1.0f;
                viz.astar_nodes = 0;
                printf("No path: start and end are not connected!\n");
            } else {
                viz.no_path = 0;
                clock_t t0 = clock();
                AStarResult result = astar_find_path(map, danger,
                                                      start, end, viz.alpha);
                clock_t t1 = clock();
                viz.plan_time_ms = (float)(t1 - t0) * 1000.0f / CLOCKS_PER_SEC;
                viz.astar_nodes = result.nodes_explored;
                current_path = result.path;
                printf("A*: path=%d steps, explored=%d, cost=%d, alpha=%.2f, time=%.2f ms\n",
                       result.path_length, result.nodes_explored,
                       result.path_cost, viz.alpha, viz.plan_time_ms);
            }
            need_replan = 0;
        }

        viz_render(map, danger, current_path, start, end, &viz,
                   dfs_visited, dfs_count, NULL, 0);
    }

    if (current_path) path_destroy(current_path);
    danger_field_destroy(danger);
    map_destroy(map);
    viz_close();
    return 0;
}
