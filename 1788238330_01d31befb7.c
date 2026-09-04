#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void (*draw)(void);
} Circle;

typedef struct Square {
    void (*draw)(void);
} Square;

void circleDraw() {
    printf("Drawing Circle\n");
}

void squareDraw() {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    Shape* shape;
    if (type == 'C') {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->draw = circleDraw;
        shape = (Shape*)circle;
    } else if (type == 'S') {
        Square* square = (Square*)malloc(sizeof(Square));
        square->draw = squareDraw;
        shape = (Shape*)square;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    shape->draw();

    free(singleton);
    free(shape);

    return 0;
}