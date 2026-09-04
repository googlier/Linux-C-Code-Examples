#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

Point create_point(int x, int y) {
    Point p = {x, y};
    return p;
}

void move_point(Point *p, int dx, int dy) {
    p->x += dx;
    p->y += dy;
}

int is_within_bounds(Point p, int width, int height) {
    return p.x >= 0 && p.x < width && p.y >= 0 && p.y < height;
}

int main() {
    srand(time(NULL));
    int width = 10, height = 10;
    Point p = create_point(5, 5);

    int moves = 10;
    for (int i = 0; i < moves; i++) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;
        move_point(&p, dx, dy);
        if (!is_within_bounds(p, width, height)) {
            move_point(&p, -dx, -dy);
        }
    }

    printf("Final position: (%d, %d)\n", p.x, p.y);

    return 0;
}