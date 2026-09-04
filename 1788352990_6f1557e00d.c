#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

void useSingleton() {
    Singleton *singleton = getInstance(42);
    printf("Singleton data: %d\n", singleton->data);
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        Shape *circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (type == 'S') {
        Shape *square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

void useFactory() {
    Shape *circle = createShape('C');
    circle->draw();
    free(circle);

    Shape *square = createShape('S');
    square->draw();
    free(square);
}

int main() {
    srand(time(NULL));

    int choice = rand() % 2;
    if (choice == 0) {
        useSingleton();
    } else {
        useFactory();
    }

    return 0;
}