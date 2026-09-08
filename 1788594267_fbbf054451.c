#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->value = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Factory Pattern
struct Shape {
    void (*draw)(void);
};

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

struct Shape* getShape(char type) {
    struct Shape* shape = NULL;
    if (type == 'C') {
        shape = (struct Shape*)malloc(sizeof(struct Shape));
        shape->draw = drawCircle;
    } else if (type == 'S') {
        shape = (struct Shape*)malloc(sizeof(struct Shape));
        shape->draw = drawSquare;
    }
    return shape;
}

void freeShape(struct Shape* shape) {
    if (shape != NULL) {
        free(shape);
    }
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton Value: %d\n", singleton->value);
        freeInstance();
    }

    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    struct Shape* shape = getShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        freeShape(shape);
    }

    return 0;
}