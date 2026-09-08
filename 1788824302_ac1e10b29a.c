#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
    }
    return instance;
}

// Factory Pattern
typedef void (*ShapeFunc)();

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

ShapeFunc shapes[] = {drawCircle, drawSquare};

void* createShape(int type) {
    if (type < 0 || type >= sizeof(shapes) / sizeof(shapes[0])) {
        return NULL;
    }
    return &shapes[type];
}

int main() {
    srand(time(NULL));
    int randomType = rand() % 2;

    void* shape = createShape(randomType);
    if (shape != NULL) {
        ((ShapeFunc)shape)();
    } else {
        printf("Invalid shape type\n");
    }

    return getInstance();
}