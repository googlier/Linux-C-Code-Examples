#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        return (Shape*)malloc(sizeof(Shape));
    } else if (type == 'R') {
        return (Shape*)malloc(sizeof(Shape));
    }
    return NULL;
}

void (*shapeDraw)(void) = NULL;

void setShape(char type) {
    if (type == 'C') {
        shapeDraw = drawCircle;
    } else if (type == 'R') {
        shapeDraw = drawRectangle;
    }
}

int main() {
    srand(time(0));
    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    setShape('C');
    shapeDraw();

    setShape('R');
    shapeDraw();

    return 0;
}