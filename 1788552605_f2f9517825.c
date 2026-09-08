#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Square {
    Shape shape;
} Square;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char* type) {
    if (strcmp(type, "Circle") == 0) {
        Shape* shape = malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(type, "Square") == 0) {
        Shape* shape = malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    // Using Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Using Factory Pattern
    Shape* shape = createShape("Circle");
    shape->draw();
    free(shape);

    shape = createShape("Square");
    shape->draw();
    free(shape);

    return 0;
}