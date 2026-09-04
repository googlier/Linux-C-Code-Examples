#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance_count >= MAX_INSTANCE) {
        fprintf(stderr, "Error: Maximum instance limit reached\n");
        exit(1);
    }
    instance.instance_count++;
    return &instance;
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
    if (type == 'c') {
        return (Shape*)malloc(sizeof(Shape));
    } else if (type == 's') {
        return (Shape*)malloc(sizeof(Shape));
    } else {
        return NULL;
    }
}

void setDrawFunction(Shape* shape, void (*drawFunc)()) {
    shape->draw = drawFunc;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;

    printf("Singleton Value: %d\n", singleton->value);

    Shape* shapes[10];
    for (int i = 0; i < 10; i++) {
        if (i % 2 == 0) {
            shapes[i] = createShape('c');
            setDrawFunction(shapes[i], drawCircle);
        } else {
            shapes[i] = createShape('s');
            setDrawFunction(shapes[i], drawSquare);
        }
        shapes[i]->draw();
    }

    for (int i = 0; i < 10; i++) {
        free(shapes[i]);
    }

    return 0;
}