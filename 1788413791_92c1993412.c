#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % MAX;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape base;
    void draw() {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Square {
    Shape base;
    void draw() {
        printf("Drawing Square\n");
    }
} Square;

Shape* createShape(char shapeType) {
    if (shapeType == 'C') {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->base.draw = (void (*)(void))circle->draw;
        return (Shape*)circle;
    } else if (shapeType == 'S') {
        Square* square = (Square*)malloc(sizeof(Square));
        square->base.draw = (void (*)(void))square->draw;
        return (Shape*)square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Method Usage
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    shape->draw();

    return 0;
}