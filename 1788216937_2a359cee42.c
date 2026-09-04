#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

int main() {
    srand(time(0));

    Shape* shapes[10];
    for (int i = 0; i < 10; i++) {
        if (rand() % 2 == 0) {
            shapes[i] = createCircle();
        } else {
            shapes[i] = createRectangle();
        }
    }

    for (int i = 0; i < 10; i++) {
        shapes[i]->draw();
        free(shapes[i]);
    }

    return 0;
}