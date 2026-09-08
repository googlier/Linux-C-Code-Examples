#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = data;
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

Shape* createShape(char shapeType) {
    if (shapeType == 'c') {
        Shape *circle = (Shape *)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (shapeType == 's') {
        Shape *square = (Shape *)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

// Adapter Design Pattern
typedef struct Square {
    void (*drawSquare)(void);
} Square;

typedef struct CircleAdapter {
    Square *square;
    void (*draw)(void);
} CircleAdapter;

void drawCircleAdapter(void) {
    ((Square *)(((CircleAdapter *)this)->square))->drawSquare();
    printf("Drawing Circle\n");
}

void *createCircleAdapter(Square *square) {
    CircleAdapter *adapter = (CircleAdapter *)malloc(sizeof(CircleAdapter));
    adapter->square = square;
    adapter->draw = drawCircleAdapter;
    return adapter;
}

int main() {
    srand(time(0));

    int data = rand() % 100;
    Singleton *singleton = getInstance(data);
    printf("Singleton Data: %d\n", singleton->data);

    char shapeType = rand() % 2 == 0 ? 'c' : 's';
    Shape *shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
    }

    Square *square = (Square *)malloc(sizeof(Square));
    square->drawSquare = drawSquare;
    void *adapter = createCircleAdapter(square);
    ((CircleAdapter *)adapter)->draw();

    free(singleton);
    free(shape);
    free(square);
    free(adapter);

    return 0;
}