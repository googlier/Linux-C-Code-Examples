#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton {
    int data;
} *instance = NULL;

struct Singleton* getSingleton(int data) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = data;
    }
    return instance;
}

// Factory Pattern
enum ShapeType {
    CIRCLE,
    SQUARE
};

struct Shape {
    void (*draw)();
};

struct Circle {
    struct Shape base;
};

struct Square {
    struct Shape base;
};

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

struct Shape* createShape(enum ShapeType type) {
    struct Shape* shape;
    if (type == CIRCLE) {
        shape = (struct Shape*)malloc(sizeof(struct Circle));
        shape->draw = drawCircle;
    } else if (type == SQUARE) {
        shape = (struct Shape*)malloc(sizeof(Square));
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    struct Singleton* singleton1 = getSingleton(42);
    struct Singleton* singleton2 = getSingleton(99);
    printf("Singleton data: %d\n", singleton1->data); // Should be 42
    printf("Singleton data: %d\n", singleton2->data); // Should be 42

    // Factory Pattern Usage
    enum ShapeType shapeType = (enum ShapeType)(rand() % 2);
    struct Shape* shape = createShape(shapeType);
    shape->draw();

    free(shape);

    return 0;
}