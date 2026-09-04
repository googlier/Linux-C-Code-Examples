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

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

typedef struct Circle {
    Shape base;
} Circle;

typedef struct Rectangle {
    Shape base;
} Rectangle;

void drawCircle(Shape* shape) {
    Circle* circle = (Circle*)shape;
    printf("Drawing Circle with data: %d\n", circle->base.data);
}

void drawRectangle(Shape* shape) {
    Rectangle* rectangle = (Rectangle*)shape;
    printf("Drawing Rectangle with data: %d\n", rectangle->base.data);
}

Shape* createShape(char type) {
    if (type == 'C') {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->base.draw = drawCircle;
        circle->base.data = rand() % 100;
        return (Shape*)circle;
    } else if (type == 'R') {
        Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
        rectangle->base.draw = drawRectangle;
        rectangle->base.data = rand() % 100;
        return (Shape*)rectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Shape* shapes[10];
    for (int i = 0; i < 10; i++) {
        char type = (rand() % 2 == 0) ? 'C' : 'R';
        shapes[i] = createShape(type);
    }

    for (int i = 0; i < 10; i++) {
        shapes[i]->draw(shapes[i]);
    }

    for (int i = 0; i < 10; i++) {
        free(shapes[i]);
    }

    return 0;
}