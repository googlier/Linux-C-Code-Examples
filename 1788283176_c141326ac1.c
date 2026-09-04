#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape base;
} Circle;

typedef struct Rectangle {
    Shape base;
} Rectangle;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* createCircle(void) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->base.draw = drawCircle;
    return (Shape*)circle;
}

Shape* createRectangle(void) {
    Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
    rectangle->base.draw = drawRectangle;
    return (Shape*)rectangle;
}

void drawShape(Shape* shape) {
    shape->draw();
}

int main(void) {
    srand(time(NULL));
    Shape* shapes[MAX];
    for (int i = 0; i < MAX; i++) {
        if (rand() % 2 == 0) {
            shapes[i] = createCircle();
        } else {
            shapes[i] = createRectangle();
        }
    }
    for (int i = 0; i < MAX; i++) {
        drawShape(shapes[i]);
    }
    for (int i = 0; i < MAX; i++) {
        free(shapes[i]);
    }
    return 0;
}