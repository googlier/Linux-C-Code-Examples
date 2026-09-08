#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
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

typedef struct Rectangle {
    void draw(void);
} Rectangle;

void Circle_draw(void) {
    printf("Drawing Circle\n");
}

void Rectangle_draw(void) {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char type) {
    if (type == 'c') {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = Circle_draw;
        return circle;
    } else if (type == 'r') {
        Shape* rectangle = (Shape*)malloc(sizeof(Shape));
        rectangle->draw = Rectangle_draw;
        return rectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton pattern usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory pattern usage
    Shape* shape = createShape('c');
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    shape = createShape('r');
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}