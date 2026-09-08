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

void printLine(Line line) {
    printf("Line from (%d, %d) to (%d, %d)\n", line.start.x, line.start.y, line.end.x, line.end.y);
}

int main() {
    srand(time(0));

    Line line;
    line.start.x = rand() % 100;
    line.start.y = rand() % 100;
    line.end.x = rand() % 100;
    line.end.y = rand() % 100;

    printLine(line);

    return 0;
}