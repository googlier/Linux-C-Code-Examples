#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Rectangle {
    Shape shape;
} Rectangle;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* createCircle(void) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    return (Shape*)circle;
}

Shape* createRectangle(void) {
    Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
    rectangle->shape.draw = drawRectangle;
    return (Shape*)rectangle;
}

// Strategy Design Pattern
typedef struct DrawingStrategy {
    void (*draw)(Shape*);
} DrawingStrategy;

void drawWithStrategy(Shape* shape, DrawingStrategy* strategy) {
    strategy->draw(shape);
}

int main(void) {
    srand(time(NULL));

    DrawingStrategy strategies[] = {
        { drawWithStrategy },
        { drawWithStrategy }
    };

    Shape* shapes[] = {
        createCircle(),
        createRectangle()
    };

    int numShapes = sizeof(shapes) / sizeof(shapes[0]);

    for (int i = 0; i < numShapes; i++) {
        DrawingStrategy strategy = strategies[rand() % 2];
        strategy.draw(shapes[i]);
    }

    for (int i = 0; i < numShapes; i++) {
        free(shapes[i]);
    }

    return 0;
}