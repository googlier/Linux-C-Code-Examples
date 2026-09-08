#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int value;
} Singleton;

static Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(int type) {
    if (type == 1) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (type == 2) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    int type = rand() % 2 + 1;
    Shape* shape = createShape(type);
    shape->draw();

    return 0;
}