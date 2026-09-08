#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Factory Design Pattern
typedef struct {
    int (*create)(void);
} ShapeFactory;

typedef struct {
    void (*draw)(void);
} Shape;

int createCircle(void) {
    return rand() % MAX_NUM;
}

void drawCircle(void) {
    printf("Drawing Circle with radius %d\n", createCircle());
}

int createSquare(void) {
    return rand() % MAX_NUM;
}

void drawSquare(void) {
    printf("Drawing Square with side %d\n", createSquare());
}

ShapeFactory circleFactory = {createCircle};
ShapeFactory squareFactory = {createSquare};

int main(void) {
    srand(time(NULL));
    ShapeFactory *factory;
    Shape *shape;

    int choice = rand() % 2;
    if (choice == 0) {
        factory = &circleFactory;
    } else {
        factory = &squareFactory;
    }

    shape = (Shape *)malloc(sizeof(Shape));
    shape->draw = factory->create;

    shape->draw();

    free(shape);

    return 0;
}