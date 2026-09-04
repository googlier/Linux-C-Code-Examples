#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static struct Singleton {
    int data;
    struct Singleton *instance;
} *singleton_instance = NULL;

struct Singleton* getSingletonInstance() {
    if (singleton_instance == NULL) {
        singleton_instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (singleton_instance != NULL) {
            singleton_instance->data = rand() % 100;
            singleton_instance->instance = singleton_instance;
        }
    }
    return singleton_instance;
}

// Factory Design Pattern
struct Shape {
    void (*draw)(void);
};

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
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

    // Singleton Pattern Usage
    struct Singleton* singleton = getSingletonInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Usage
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    struct Shape* shape = createShape(shapeType);
    shape->draw();

    free(shape);

    return 0;
}