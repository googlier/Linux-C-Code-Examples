#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Square {
    Shape shape;
} Square;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = drawCircle;
        return (Shape*)circle;
    } else if (strcmp(shapeType, "square") == 0) {
        Square* square = (Square*)malloc(sizeof(Square));
        square->shape.draw = drawSquare;
        return (Shape*)square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Shape* shapes[5];
    for (int i = 0; i < 5; i++) {
        if (rand() % 2 == 0) {
            shapes[i] = createShape("circle");
        } else {
            shapes[i] = createShape("square");
        }
        shapes[i]->draw();
    }

    for (int i = 0; i < 5; i++) {
        free(shapes[i]);
    }

    return 0;
}