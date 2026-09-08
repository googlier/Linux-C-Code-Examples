#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
    void draw() {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Square {
    Shape shape;
    void draw() {
        printf("Drawing Square\n");
    }
} Square;

Shape* createShape(char type) {
    if (type == 'c') {
        return (Shape*)malloc(sizeof(Circle));
    } else if (type == 's') {
        return (Shape*)malloc(sizeof(Square));
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Factory Method Usage
    char shapeType = rand() % 2 == 0 ? 'c' : 's';
    Shape* shape = createShape(shapeType);
    shape->draw();
    free(shape);

    return 0;
}