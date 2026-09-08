#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
enum ShapeType { CIRCLE, SQUARE };

struct Shape {
    void (*draw)(void);
};

void drawCircle(void) {
    printf("Drawing a circle\n");
}

void drawSquare(void) {
    printf("Drawing a square\n");
}

struct Shape* createShape(enum ShapeType type) {
    struct Shape* shape = (struct Shape*)malloc(sizeof(struct Shape));
    switch (type) {
        case CIRCLE:
            shape->draw = drawCircle;
            break;
        case SQUARE:
            shape->draw = drawSquare;
            break;
    }
    return shape;
}

int main() {
    srand(time(0));

    struct Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    enum ShapeType shapeType = rand() % 2;
    struct Shape* shape = createShape(shapeType);
    shape->draw();

    free(singletonInstance);
    free(shape);

    return 0;
}