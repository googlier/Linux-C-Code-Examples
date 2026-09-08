#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Circle is drawn\n");
}

void drawSquare(void) {
    printf("Square is drawn\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (type == 'S') {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct DrawingStrategy {
    void (*draw)(void);
} DrawingStrategy;

void drawWithPen(void) {
    printf("Drawing with pen\n");
}

void drawWithBrush(void) {
    printf("Drawing with brush\n");
}

void drawShape(Shape* shape, DrawingStrategy* strategy) {
    strategy->draw();
    shape->draw();
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;

    Singleton* singleton = getInstance(value);
    printf("Singleton Value: %d\n", singleton->value);

    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);

    DrawingStrategy* strategy = rand() % 2 == 0 ? (DrawingStrategy*)&drawWithPen : (DrawingStrategy*)&drawWithBrush;
    drawShape(shape, strategy);

    free(shape);
    free(singleton);

    return 0;
}