#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
enum ShapeType {CIRCLE, RECTANGLE};

struct Shape {
    void (*draw)(void);
};

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawRectangle() {
    printf("Drawing a Rectangle\n");
}

struct Shape* createShape(enum ShapeType type) {
    struct Shape *shape = (struct Shape*) malloc(sizeof(struct Shape));
    if (type == CIRCLE) {
        shape->draw = drawCircle;
    } else if (type == RECTANGLE) {
        shape->draw = drawRectangle;
    }
    return shape;
}

int main() {
    srand(time(0));

    struct Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    enum ShapeType shapeType = rand() % 2;
    struct Shape *shape = createShape(shapeType);
    shape->draw();

    return 0;
}