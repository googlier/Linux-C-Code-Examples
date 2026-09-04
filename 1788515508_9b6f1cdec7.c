#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    void (*draw)(void);
} Shape;

typedef struct {
    Shape shape;
    int x, y;
} Circle;

typedef struct {
    Shape shape;
    int x, y, width, height;
} Rectangle;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawRectangle(void) {
    printf("Drawing a Rectangle\n");
}

Shape* createCircle(int x, int y) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->x = x;
    circle->y = y;
    circle->shape.draw = drawCircle;
    return (Shape*)circle;
}

Shape* createRectangle(int x, int y, int width, int height) {
    Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
    rectangle->x = x;
    rectangle->y = y;
    rectangle->width = width;
    rectangle->height = height;
    rectangle->shape.draw = drawRectangle;
    return (Shape*)rectangle;
}

int main() {
    srand(time(0));

    int shapeType = rand() % 2;
    Shape* shape;

    if (shapeType == 0) {
        shape = createCircle(10, 10);
    } else {
        shape = createRectangle(10, 10, 50, 30);
    }

    shape->draw();

    free(shape);

    return 0;
}