#include "helper.hpp"
#include <cassert>
#include <ncurses.h>
#include <unistd.h>

char intensity(double val) {
    char pool[] = " .,-~:;=!*#$@";
    int idx = floor(val * 13);
    if (idx < 0)
        idx = 0;
    else if (idx > 12)
        idx = 12;
    return pool[idx];
}

void draw_frame(double time, shader_fn fn) {
    struct vars uniforms = {
        .coords = Vec2(),
        .resolution =
            Vec2({static_cast<double>(COLS), static_cast<double>(LINES)}),
        .time = time,
    };

    for (int y = 0; y < LINES; y++) {
        for (int x = 0; x < COLS; x++) {
            uniforms.coords.x() = x;
            uniforms.coords.y() = LINES - y;

            char val = fn(uniforms);
            mvaddch(y, x, val);
        }
    }
}

double get_cur_time() {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1000000000;
}

void shader_loop(shader_fn fn) {
    double start_time = get_cur_time();
    initscr();
    while (true) {
        clear();
        draw_frame(get_cur_time() - start_time, fn);
        refresh();
        usleep(40000);
    }
}
