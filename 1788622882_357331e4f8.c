#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Factory design pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void draw(void);
} Circle;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawShape(Shape* shape) {
    shape->draw();
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Shape* shape;
    if (choice == 0) {
        Circle circle;
        circle.draw = drawCircle;
        shape = (Shape*)&circle;
    } else {
        shape = NULL;
    }

    if (shape != NULL) {
        drawShape(shape);
    } else {
        printf("No shape to draw\n");
    }

    Singleton* singletonInstance = getInstance();
    singletonInstance->data = 42;
    printf("Singleton data: %d\n", singletonInstance->data);

    return 0;
}