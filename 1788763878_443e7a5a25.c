#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
    struct Singleton* (*getInstance)();
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
        instance->getInstance = getInstance;
    }
    return instance;
}

// Factory Design Pattern
struct Shape {
    void (*draw)();
};

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
}

struct Shape* createShape(char type) {
    struct Shape* shape;
    if (type == 'C') {
        shape = (struct Shape*)malloc(sizeof(struct Shape));
        shape->draw = drawCircle;
    } else if (type == 'S') {
        shape = (struct Shape*)malloc(sizeof(struct Shape));
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    // Test Singleton
    struct Singleton* s1 = getInstance();
    struct Singleton* s2 = getInstance();
    printf("Singleton Data: %d\n", s1->data);
    printf("Same Instance: %d\n", (s1 == s2));

    // Test Factory
    char shapeType = (rand() % 2 == 0) ? 'C' : 'S';
    struct Shape* shape = createShape(shapeType);
    shape->draw();

    return 0;
}