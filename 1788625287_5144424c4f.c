#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON getInstance()

typedef struct Singleton {
    int data;
    struct Singleton* instance;
    Singleton() {
        data = rand() % 100;
        instance = NULL;
    }
    Singleton* getInstance() {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
        }
        return instance;
    }
} Singleton;

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

typedef struct Circle implements Shape {
    void draw() {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Rectangle implements Shape {
    void draw() {
        printf("Drawing Rectangle\n");
    }
} Rectangle;

Shape* factoryMethod(char* shapeType) {
    if (strcmp(shapeType, "Circle") == 0) {
        return (Shape*)malloc(sizeof(Circle));
    } else if (strcmp(shapeType, "Rectangle") == 0) {
        return (Shape*)malloc(sizeof(Rectangle));
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Using Singleton Design Pattern
    Singleton* singleton = SINGLETON;
    printf("Singleton Data: %d\n", singleton->data);

    // Using Factory Method Design Pattern
    Shape* shape = factoryMethod("Circle");
    shape->draw();
    free(shape);

    shape = factoryMethod("Rectangle");
    shape->draw();
    free(shape);

    return 0;
}