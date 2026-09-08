#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

typedef struct Circle {
    Shape shape;
    int radius;
} Circle;

typedef struct Rectangle {
    Shape shape;
    int width;
    int height;
} Rectangle;

void drawCircle(Shape* shape) {
    Circle* circle = (Circle*)shape;
    printf("Drawing Circle with radius: %d\n", circle->radius);
}

void drawRectangle(Shape* shape) {
    Rectangle* rectangle = (Rectangle*)shape;
    printf("Drawing Rectangle with width: %d and height: %d\n", rectangle->width, rectangle->height);
}

Shape* createShape(int type) {
    if (type == 0) {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = drawCircle;
        circle->radius = rand() % 10;
        return (Shape*)circle;
    } else {
        Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
        rectangle->shape.draw = drawRectangle;
        rectangle->width = rand() % 10;
        rectangle->height = rand() % 10;
        return (Shape*)rectangle;
    }
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Shape* shapes[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        shapes[i] = createShape(rand() % 2);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        shapes[i]->draw(shapes[i]);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (shapes[i] != NULL) {
            free(shapes[i]);
        }
    }

    return 0;
}