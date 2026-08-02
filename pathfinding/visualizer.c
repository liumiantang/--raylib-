#include "visualizer.h"
#include "raylib.h"
#include <stdio.h>
#include <string.h>

static Color tile_colors[] = {
    {220, 220, 220, 255},
    {60,  60,  60,  255},
    {60,  180, 75,  255},
    {240, 100, 50,  255},
};

static Color dfs_color    = {100, 149, 237, 255};
static Color astar_closed = {100, 149, 237, 150};
static Color path_color   = {255, 50,  50,  255};
static Color start_color  = {50,  200, 50,  255};
static Color end_color    = {255, 50,  50,  255};

#define FONT_TITLE 20
#define FONT_BODY  16
#define LINE_TITLE 28
#define LINE_BODY  22

static Color danger_gradient(float t) {
    if (t < 0.5f) {
        float s = t / 0.5f;
        return (Color){(unsigned char)(255*s), 255, (unsigned char)(255*(1-s)), 120};
    } else {
        float s = (t - 0.5f) / 0.5f;
        return (Color){255, (unsigned char)(255*(1-s)), 0, (unsigned char)(120+60*s)};
    }
}

void viz_init(int screen_w, int screen_h) {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screen_w, screen_h, "Path Planning - A* & DFS + Danger Field");
    SetTargetFPS(60);
}

void viz_render(GridMap* map, DangerField* danger, PathList path,
                Point start, Point end, Visualizer* viz,
                int* dfs_visited, int dfs_count,
                int* astar_visited, int astar_count) {
    int sw = GetScreenWidth(), sh = GetScreenHeight();
    BeginDrawing();
    ClearBackground((Color){30, 30, 45, 255});

    int cs = viz->cell_size, ox = viz->offset_x, oy = viz->offset_y;

    // Grid cells
    for (int y = 0; y < map->height; y++) {
        for (int x = 0; x < map->width; x++) {
            int px = x*cs+ox, py = y*cs+oy;
            TileType tile = map_get_tile(map, x, y);
            DrawRectangle(px, py, cs-1, cs-1, tile_colors[tile]);

            if (viz->show_astar && tile == TILE_EMPTY) {
                int idx = y*map->width + x;
                for (int i = 0; i < astar_count; i++)
                    if (astar_visited[i] == idx)
                        { DrawRectangle(px, py, cs-1, cs-1, astar_closed); break; }
            }
            if (viz->show_dfs && tile == TILE_EMPTY) {
                int idx = y*map->width + x;
                for (int i = 0; i < dfs_count; i++)
                    if (dfs_visited[i] == idx)
                        { DrawRectangle(px, py, cs-1, cs-1, dfs_color); break; }
            }
        }
    }


    // Danger heatmap overlay
    if (viz->show_danger && danger) {
        for (int y = 0; y < map->height; y++) {
            for (int x = 0; x < map->width; x++) {
                if (map_get_tile(map, x, y) != TILE_EMPTY) continue;
                float dv = danger_field_get(danger, x, y);
                if (dv > 0.01f) {
                    DrawRectangle(x*cs+ox, y*cs+oy, cs-1, cs-1, danger_gradient(dv));
                }
            }
        }
    }
    // Grid lines
    Color gl = {100, 100, 120, 255};
    for (int y = 0; y <= map->height; y++) DrawLine(ox, y*cs+oy, map->width*cs+ox, y*cs+oy, gl);
    for (int x = 0; x <= map->width; x++)  DrawLine(x*cs+ox, oy, x*cs+ox, map->height*cs+oy, gl);

    // Start / End
    DrawCircle(start.x*cs+cs/2+ox, start.y*cs+cs/2+oy, cs/3, start_color);
    DrawCircle(end.x*cs+cs/2+ox,   end.y*cs+cs/2+oy,   cs/3, end_color);

    // Path
    if (path) {
        PathNode *node = path, *prev = NULL;
        while (node) {
            if (prev)
                DrawLineEx((Vector2){prev->pos.x*cs+cs/2+ox, prev->pos.y*cs+cs/2+oy},
                           (Vector2){node->pos.x*cs+cs/2+ox, node->pos.y*cs+cs/2+oy},
                           4.0f, path_color);
            prev = node; node = node->next;
        }
    }

    // ── NO PATH overlay ──
    if (viz->no_path) {
        const char* msg = "NO PATH";
        int fsz = cs * 2;
        if (fsz < 40) fsz = 40;
        int tw = MeasureText(msg, fsz);
        DrawText(msg, (sw-tw)/2, (sh-fsz)/2, fsz, (Color){255, 80, 80, 220});
    }

    // ── UI panels ──
    Color bg  = {0,   0,   0,   200};
    Color bdr = {80,  80,  100, 255};

    // Controls panel (top-left)
    int pw = 420, ph = 200;
    DrawRectangle(10, 10, pw, ph, bg); DrawRectangleLines(10, 10, pw, ph, bdr);
    char buf[256];
    int yp = 16;
    DrawText("Controls:", 18, yp, FONT_TITLE, WHITE); yp += LINE_TITLE;
    DrawText("  [W] Wall mode  [E] Danger mode", 18, yp, FONT_BODY, LIGHTGRAY); yp += LINE_BODY;
    DrawText("  Left click: place  Right click: erase", 18, yp, FONT_BODY, LIGHTGRAY); yp += LINE_BODY;
    DrawText("  [1] Set start  [2] Set end  [R] Replan", 18, yp, FONT_BODY, LIGHTGRAY); yp += LINE_BODY;
    DrawText("  [D] DFS demo  [G] Danger heatmap", 18, yp, FONT_BODY, LIGHTGRAY); yp += LINE_BODY;
    DrawText("  [A] A* vis  [F] DFS vis", 18, yp, FONT_BODY, LIGHTGRAY); yp += LINE_BODY;
    DrawText("  [[/]] Adjust risk", 18, yp, FONT_BODY, LIGHTGRAY); yp += LINE_BODY;
    DrawText("  Scroll: zoom  Drag: pan", 18, yp, FONT_BODY, LIGHTGRAY);

    // Status panel (top-right)
    int swx = 340, shx = 260;
    int sx = sw - swx - 10;
    DrawRectangle(sx, 10, swx, shx, bg); DrawRectangleLines(sx, 10, swx, shx, bdr);
    int sy = 16;
    if (path) {
        int pl = 0; PathNode* pn = path;
        while (pn) { pl++; pn = pn->next; }
        snprintf(buf, sizeof(buf), "Path: %d steps", pl);
        DrawText(buf, sx+8, sy, FONT_BODY, WHITE); sy += LINE_BODY;
    }
    snprintf(buf, sizeof(buf), "Map: %dx%d  Cell: %dpx", map->width, map->height, cs);
    DrawText(buf, sx+8, sy, FONT_BODY, WHITE); sy += LINE_BODY;
    snprintf(buf, sizeof(buf), "Mode: %s",
             viz->draw_mode == 0 ? "Wall" : "Danger");
    DrawText(buf, sx+8, sy, FONT_BODY, WHITE); sy += LINE_BODY;
    snprintf(buf, sizeof(buf), "Risk: %.2f  Danger: %s",
             viz->alpha, viz->show_danger ? "ON" : "OFF");
    DrawText(buf, sx+8, sy, FONT_BODY, WHITE); sy += LINE_BODY;

    // ── Live performance data ──
    snprintf(buf, sizeof(buf), "DFS visited: %d nodes", viz->dfs_nodes);
    DrawText(buf, sx+8, sy, FONT_BODY, WHITE); sy += LINE_BODY;
    snprintf(buf, sizeof(buf), "A* explored: %d nodes", viz->astar_nodes);
    DrawText(buf, sx+8, sy, FONT_BODY, WHITE); sy += LINE_BODY;
    if (viz->plan_time_ms >= 0) {
        snprintf(buf, sizeof(buf), "Plan time: %.2f ms", viz->plan_time_ms);
        DrawText(buf, sx+8, sy, FONT_BODY, WHITE); sy += LINE_BODY;
    }

    snprintf(buf, sizeof(buf), "A*: %s  DFS: %s",
             viz->show_astar ? "ON" : "OFF",
             viz->show_dfs ? "ON" : "OFF");
    DrawText(buf, sx+8, sy, FONT_BODY, WHITE); sy += LINE_BODY;
    snprintf(buf, sizeof(buf), "Start: (%d,%d)  End: (%d,%d)",
             start.x, start.y, end.x, end.y);
    DrawText(buf, sx+8, sy, FONT_BODY, WHITE);

    EndDrawing();
}

int viz_handle_input(GridMap* map, DangerField* danger,
                     Point* start, Point* end, Visualizer* viz,
                     int* need_replan, int* need_danger_recalc,
                     int* run_dfs) {
    int edited = 0;
    Vector2 mouse = GetMousePosition();
    int gx = (int)((mouse.x - viz->offset_x) / viz->cell_size);
    int gy = (int)((mouse.y - viz->offset_y) / viz->cell_size);

    float wheel = GetMouseWheelMove();
    if (wheel != 0) {
        int ns = viz->cell_size + (int)(wheel * 4);
        if (ns < 8) ns = 8; if (ns > 64) ns = 64;
        float mx = mouse.x - viz->offset_x, my = mouse.y - viz->offset_y;
        float ratio = (float)ns / viz->cell_size;
        viz->offset_x = (int)(mouse.x - mx*ratio);
        viz->offset_y = (int)(mouse.y - my*ratio);
        viz->cell_size = ns;
    }

    if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) {
        Vector2 d = GetMouseDelta();
        viz->offset_x += (int)d.x; viz->offset_y += (int)d.y;
    }

    if (gx >= 0 && gx < map->width && gy >= 0 && gy < map->height) {
        TileType cur = map_get_tile(map, gx, gy);
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            if (viz->draw_mode == 0 && cur == TILE_EMPTY)
                { map_set_tile(map, gx, gy, TILE_WALL); edited = 1; }
            else if (viz->draw_mode == 1 && cur == TILE_EMPTY)
                { map_set_tile(map, gx, gy, TILE_DANGER); edited = 1; }
        }
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            if (cur == TILE_WALL || cur == TILE_DANGER)
                { map_set_tile(map, gx, gy, TILE_EMPTY); edited = 1; }
        }
    }

    if (IsKeyPressed(KEY_W)) viz->draw_mode = 0;
    if (IsKeyPressed(KEY_E)) viz->draw_mode = 1;
    if (IsKeyPressed(KEY_G)) viz->show_danger = !viz->show_danger;
    if (IsKeyPressed(KEY_ONE))
        { if (gx >= 0 && gx < map->width && gy >= 0 && gy < map->height)
            { start->x = gx; start->y = gy; *need_replan = 1; } }
    if (IsKeyPressed(KEY_TWO))
        { if (gx >= 0 && gx < map->width && gy >= 0 && gy < map->height)
            { end->x = gx; end->y = gy; *need_replan = 1; } }
    if (IsKeyPressed(KEY_R)) *need_replan = 1;
    if (IsKeyPressed(KEY_D)) *run_dfs = 1;
    if (IsKeyPressed(KEY_A)) viz->show_astar = !viz->show_astar;
    if (IsKeyPressed(KEY_F)) viz->show_dfs = !viz->show_dfs;
    if (IsKeyPressed(KEY_LEFT_BRACKET))
        { viz->alpha -= 0.05f; if (viz->alpha < 0.0f) viz->alpha = 0.0f; *need_replan = 1; }
    if (IsKeyPressed(KEY_RIGHT_BRACKET))
        { viz->alpha += 0.05f; if (viz->alpha > 1.0f) viz->alpha = 1.0f; *need_replan = 1; }

    if (edited) { *need_danger_recalc = 1; *need_replan = 1; }
    return edited;
}

void viz_close(void) { CloseWindow(); }
