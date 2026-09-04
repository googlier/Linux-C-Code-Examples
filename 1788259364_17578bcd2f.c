#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* getShape(char type) {
    if (type == 'C') {
        static Shape shape = {drawCircle};
        return &shape;
    } else if (type == 'S') {
        static Shape shape = {drawSquare};
        return &shape;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();
    instance1->value = 10;
    printf("Singleton Value: %d\n", instance2->value);

    // Factory Pattern Usage
    char shapeType = (rand() % 2 == 0) ? 'C' : 'S';
    Shape* shape = getShape(shapeType);
    if (shape != NULL) {
        shape->draw();
    }

    return 0;
}