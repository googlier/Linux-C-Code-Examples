#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

#define MAX 100

typedef struct _Singleton {
    int data;
    struct _Singleton *instance;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = rand() % MAX;
        instance->instance = instance;
    }
    return instance;
}

// Factory Pattern

typedef struct _Shape {
    void (*draw)(void);
} Shape;

typedef struct _Circle {
    Shape base;
    void (*draw)(void);
} Circle;

typedef struct _Square {
    Shape base;
    void (*draw)(void);
} Square;

void CircleDraw(void) {
    printf("Drawing Circle\n");
}

void SquareDraw(void) {
    printf("Drawing Square\n");
}

Shape* ShapeCreate(char shapeType) {
    if (shapeType == 'c') {
        Circle *circle = (Circle *)malloc(sizeof(Circle));
        circle->base.draw = CircleDraw;
        return (Shape *)circle;
    } else if (shapeType == 's') {
        Square *square = (Square *)malloc(sizeof(Square));
        square->base.draw = SquareDraw;
        return (Shape *)square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton *singleton = SingletonGetInstance();
    printf("Singleton Data: %d\n", singleton->data);

    char shapeType = 'c' + (rand() % 2);
    Shape *shape = ShapeCreate(shapeType);
    shape->draw();

    return 0;
}