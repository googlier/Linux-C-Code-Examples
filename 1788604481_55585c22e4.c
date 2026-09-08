#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

void printSingletonValue() {
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle(struct Shape* shape) {
    printf("Drawing Circle\n");
}

void drawSquare(struct Shape* shape) {
    printf("Drawing Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* circle = malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape* square = malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

void drawShapes(Shape** shapes, int count) {
    for (int i = 0; i < count; i++) {
        shapes[i]->draw(shapes[i]);
    }
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    printSingletonValue();

    // Factory Pattern Usage
    Shape* shapes[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (i % 2 == 0) {
            shapes[i] = createShape("circle");
        } else {
            shapes[i] = createShape("square");
        }
    }
    drawShapes(shapes, ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        free(shapes[i]);
    }

    return 0;
}