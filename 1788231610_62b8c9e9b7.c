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
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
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
    if (type == 'C') {
        static Circle circle = {{circle.draw}};
        return (Shape*)&circle;
    } else if (type == 'S') {
        static Square square = {{square.draw}};
        return (Shape*)&square;
    }
    return NULL;
}

int main() {
    srand(time(0));
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    shape->draw();
    Singleton* singleton = getInstance();
    singleton->value = 42;
    printf("Singleton Value: %d\n", singleton->value);
    return 0;
}