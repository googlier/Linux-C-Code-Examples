#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static struct Singleton {
    int data;
    struct Singleton *instance;
} *instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        if (instance != NULL) {
            instance->data = rand() % 100;
            instance->instance = instance;
        }
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle(struct Shape *shape) {
    printf("Drawing Circle\n");
}

void drawSquare(struct Shape *shape) {
    printf("Drawing Square\n");
}

Shape* createShape(char shapeType) {
    Shape* shape = NULL;
    if (shapeType == 'C') {
        shape = (Shape*) malloc(sizeof(Shape));
        shape->draw = drawCircle;
    } else if (shapeType == 'S') {
        shape = (Shape*) malloc(sizeof(Shape));
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(0));

    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    char shapeType = 'C' + rand() % 2;
    Shape* shape = createShape(shapeType);
    shape->draw(shape);

    return 0;
}