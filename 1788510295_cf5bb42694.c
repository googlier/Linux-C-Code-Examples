#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory method implementation
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
    int radius;
} Circle;

typedef struct Square {
    Shape shape;
    int side;
} Square;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(int type, int param) {
    if (type == 0) {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = drawCircle;
        circle->radius = param;
        return (Shape*)circle;
    } else if (type == 1) {
        Square* square = (Square*)malloc(sizeof(Square));
        square->shape.draw = drawSquare;
        square->side = param;
        return (Shape*)square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    int choice = rand() % 2;
    int param = rand() % 10;

    Shape* shape = createShape(choice, param);
    shape->draw();

    Singleton* singleton = getInstance(param);
    printf("Singleton Value: %d\n", singleton->value);

    return 0;
}