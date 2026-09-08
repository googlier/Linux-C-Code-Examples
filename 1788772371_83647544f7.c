#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

Shape* createShape(char type) {
    if (type == 'C') {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->base.draw = (void (*)(void))(&Circle_draw);
        return (Shape*)circle;
    } else if (type == 'S') {
        Square* square = (Square*)malloc(sizeof(Square));
        square->base.draw = (void (*)(void))(&Square_draw);
        return (Shape*)square;
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Using Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Using Factory
    char shapeType = (rand() % 2 == 0) ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    shape->draw();

    return 0;
}