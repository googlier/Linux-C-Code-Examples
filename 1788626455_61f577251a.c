#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 42;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(int type) {
    if (type == 1) {
        return (Shape*)malloc(sizeof(Shape));
    } else if (type == 2) {
        return (Shape*)malloc(sizeof(Shape));
    }
    return NULL;
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int shapeType = rand() % 2 + 1;
    Shape* shape = createShape(shapeType);
    if (shapeType == 1) {
        shape->draw = drawCircle;
    } else if (shapeType == 2) {
        shape->draw = drawSquare;
    }
    shape->draw();

    free(shape);
    free(singleton);

    return 0;
}