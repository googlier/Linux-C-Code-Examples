#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int width;
    int height;
} Rectangle;

typedef struct {
    Point center;
    int radius;
} Circle;

void initializeShapes(Point *points, Rectangle *rectangles, Circle *circles, int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
        rectangles[i].width = rand() % 50 + 1;
        rectangles[i].height = rand() % 50 + 1;
        circles[i].center.x = rand() % 100;
        circles[i].center.y = rand() % 100;
        circles[i].radius = rand() % 25 + 1;
    }
}

void printShapes(Point *points, Rectangle *rectangles, Circle *circles, int n) {
    for (int i = 0; i < n; i++) {
        printf("Point %d: (%d, %d)\n", i, points[i].x, points[i].y);
        printf("Rectangle %d: Width = %d, Height = %d\n", i, rectangles[i].width, rectangles[i].height);
        printf("Circle %d: Center = (%d, %d), Radius = %d\n", i, circles[i].center.x, circles[i].center.y, circles[i].radius);
    }
}

int main() {
    const int n = 5;
    Point points[n];
    Rectangle rectangles[n];
    Circle circles[n];

    initializeShapes(points, rectangles, circles, n);
    printShapes(points, rectangles, circles, n);

    return 0;
}