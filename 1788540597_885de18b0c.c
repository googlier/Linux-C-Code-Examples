#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = val;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void (*draw)(void);
} Circle;

typedef struct Square {
    void (*draw)(void);
} Square;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char shapeType) {
    if (shapeType == 'C') {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->draw = drawCircle;
        return (Shape*)circle;
    } else if (shapeType == 'S') {
        Square* square = (Square*)malloc(sizeof(Square));
        square->draw = drawSquare;
        return (Shape*)square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int val = rand() % 100;
    Singleton* singleton = getInstance(val);
    printf("Singleton Value: %d\n", singleton->value);

    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    if (shape) {
        shape->draw();
    }

    return 0;
}