#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

// Factory Method Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Rectangle {
    Shape shape;
} Rectangle;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char shapeType) {
    if (shapeType == 'C') {
        Circle *circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = drawCircle;
        return (Shape*)circle;
    } else if (shapeType == 'R') {
        Rectangle *rectangle = (Rectangle*)malloc(sizeof(Rectangle));
        rectangle->shape.draw = drawRectangle;
        return (Shape*)rectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    char shapeType = rand() % 2 == 0 ? 'C' : 'R';
    Shape *shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}