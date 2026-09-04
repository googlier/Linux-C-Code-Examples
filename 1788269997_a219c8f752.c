#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = 0;
        instance->value = 0;
    }
    instance->instance++;
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        return (Shape*)malloc(sizeof(Shape));
    } else if (type == 'S') {
        return (Shape*)malloc(sizeof(Shape));
    }
    return NULL;
}

void (*getDrawFunction(Shape* shape))(void) {
    if (shape != NULL) {
        if (shape == (Shape*)drawCircle) {
            return drawCircle;
        } else if (shape == (Shape*)drawSquare) {
            return drawSquare;
        }
    }
    return NULL;
}

// Main Function
int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton instance count: %d\n", singleton->instance);

    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        void (*drawFunc)(void) = getDrawFunction(shape);
        if (drawFunc != NULL) {
            drawFunc();
        }
        free(shape);
    }

    return 0;
}