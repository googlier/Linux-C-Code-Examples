#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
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
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    if (type == 1) {
        shape->draw = drawCircle;
    } else if (type == 2) {
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    singleton->value = 42;
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    int shapeType = rand() % 2 + 1;
    Shape* shape = createShape(shapeType);
    shape->draw();

    free(shape);

    return 0;
}