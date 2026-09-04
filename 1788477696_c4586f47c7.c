#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int count = 0;
    if (count < MAX_INSTANCES && instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        count++;
    }
    return instance;
}

// Factory design pattern
typedef enum ShapeType {
    CIRCLE,
    SQUARE
} ShapeType;

typedef struct Shape {
    void (*draw)();
} Shape;

Shape* createCircle() {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    shape->draw = (void(*)())printf("Drawing Circle\n");
    return shape;
}

Shape* createSquare() {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    shape->draw = (void(*)())printf("Drawing Square\n");
    return shape;
}

Shape* getShape(ShapeType type) {
    switch (type) {
        case CIRCLE:
            return createCircle();
        case SQUARE:
            return createSquare();
        default:
            return NULL;
    }
}

int main() {
    srand(time(NULL));

    // Singleton usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory usage
    ShapeType shapeType = rand() % 2;
    Shape* shape = getShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}