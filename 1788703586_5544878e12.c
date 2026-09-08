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

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void draw() {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Square {
    void draw() {
        printf("Drawing Square\n");
    }
} Square;

Shape* createShape(char shapeType) {
    if (shapeType == 'C') {
        return (Shape*)malloc(sizeof(Circle));
    } else if (shapeType == 'S') {
        return (Shape*)malloc(sizeof(Square));
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Method Pattern Usage
    char shapeType = (rand() % 2) == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    shape->draw();
    free(shape);

    return 0;
}