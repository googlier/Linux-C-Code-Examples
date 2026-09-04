#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
    void draw(void);
} Circle;

typedef struct Square {
    Shape shape;
    void draw(void);
} Square;

void circleDraw(void) {
    printf("Drawing Circle\n");
}

void squareDraw(void) {
    printf("Drawing Square\n");
}

Shape* createCircle(void) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = circleDraw;
    return (Shape*)circle;
}

Shape* createSquare(void) {
    Square* square = (Square*)malloc(sizeof(Square));
    square->shape.draw = squareDraw;
    return (Shape*)square;
}

int main() {
    srand(time(0));
    Shape* shape;

    int choice = rand() % 2;
    if (choice == 0) {
        shape = createCircle();
    } else {
        shape = createSquare();
    }

    shape->draw();

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    free(shape);

    return 0;
}