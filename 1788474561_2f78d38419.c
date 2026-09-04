#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory pattern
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

Shape* createShape(char type) {
    if (type == 'c') {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (type == 's') {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton pattern
    int randomData = rand() % 100;
    Singleton* singletonInstance = getInstance(randomData);
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Factory pattern
    char shapeType = rand() % 2 == 0 ? 'c' : 's';
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}