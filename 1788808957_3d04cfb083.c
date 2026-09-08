#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point start;
    Point end;
} Line;

void draw_line(Line line) {
    printf("Drawing line from (%d,%d) to (%d,%d)\n", line.start.x, line.start.y, line.end.x, line.end.y);
}

void reverse_line(Line *line) {
    Point temp = line->start;
    line->start = line->end;
    line->end = temp;
}

int main() {
    srand(time(NULL));

    Line line;
    line.start.x = rand() % 100;
    line.start.y = rand() % 100;
    line.end.x = rand() % 100;
    line.end.y = rand() % 100;

    printf("Original line: ");
    draw_line(line);

    reverse_line(&line);

    printf("Reversed line: ");
    draw_line(line);

    return 0;
}