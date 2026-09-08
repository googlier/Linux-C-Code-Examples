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
    int width, height;
} Rectangle;

void drawCircle(void) {
    printf("Drawing a circle\n");
}

void drawRectangle(void) {
    printf("Drawing a rectangle\n");
}

Circle* createCircle(int x, int y) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    circle->x = x;
    circle->y = y;
    return circle;
}

Rectangle* createRectangle(int width, int height) {
    Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
    rectangle->shape.draw = drawRectangle;
    rectangle->width = width;
    rectangle->height = height;
    return rectangle;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void*);
} Strategy;

void strategy1(void* context) {
    printf("Executing strategy 1\n");
}

void strategy2(void* context) {
    printf("Executing strategy 2\n");
}

Strategy* createStrategy1(void) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategy1;
    return strategy;
}

Strategy* createStrategy2(void) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = strategy2;
    return strategy;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Shape* shape;
    if (choice == 0) {
        shape = (Shape*)createCircle(rand() % 10, rand() % 10);
    } else {
        shape = (Shape*)createRectangle(rand() % 10, rand() % 10);
    }

    shape->draw();

    Strategy* strategy;
    choice = rand() % 2;
    if (choice == 0) {
        strategy = createStrategy1();
    } else {
        strategy = createStrategy2();
    }

    strategy->execute(shape);

    return 0;
}