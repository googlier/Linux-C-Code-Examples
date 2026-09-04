#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point points[4];
} Rectangle;

Rectangle createRectangle(int x1, int y1, int x2, int y2) {
    Rectangle rect;
    rect.points[0] = (Point){x1, y1};
    rect.points[1] = (Point){x2, y1};
    rect.points[2] = (Point){x2, y2};
    rect.points[3] = (Point){x1, y2};
    return rect;
}

int pointInRectangle(Point point, Rectangle rect) {
    return (point.x >= rect.points[0].x && point.x <= rect.points[1].x &&
            point.y >= rect.points[0].y && point.y <= rect.points[2].y);
}

int main() {
    srand(time(NULL));

    int x1 = rand() % 100;
    int y1 = rand() % 100;
    int x2 = rand() % 100;
    int y2 = rand() % 100;

    if (x2 < x1) {
        int temp = x1;
        x1 = x2;
        x2 = temp;
    }

    if (y2 < y1) {
        int temp = y1;
        y1 = y2;
        y2 = temp;
    }

    Rectangle rect = createRectangle(x1, y1, x2, y2);

    Point testPoint = (Point){rand() % 100, rand() % 100};

    if (pointInRectangle(testPoint, rect)) {
        printf("Point is inside the rectangle\n");
    } else {
        printf("Point is outside the rectangle\n");
    }

    return 0;
}