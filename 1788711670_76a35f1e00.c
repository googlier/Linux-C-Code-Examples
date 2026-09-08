#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->value = val;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        return (Shape *)malloc(sizeof(Shape));
    } else if (type == 'S') {
        return (Shape *)malloc(sizeof(Shape));
    }
    return NULL;
}

void setDraw(Shape *shape, char type) {
    if (type == 'C') {
        shape->draw = drawCircle;
    } else if (type == 'S') {
        shape->draw = drawSquare;
    }
}

int main() {
    srand(time(NULL));

    // Using Singleton Pattern
    Singleton *singleton1 = getInstance(10);
    Singleton *singleton2 = getInstance(20);
    printf("Singleton Value 1: %d\n", singleton1->value);
    printf("Singleton Value 2: %d\n", singleton2->value);

    // Using Factory Pattern
    Shape *shape = createShape('C');
    setDraw(shape, 'C');
    shape->draw();

    free(shape);

    return 0;
}