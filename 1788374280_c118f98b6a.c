#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
    void (*draw)(void);
} Circle;

typedef struct Rectangle {
    Shape shape;
    void (*draw)(void);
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

    Shape *shape = createShape('C');
    shape->draw();

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    free(shape);
    free(singleton->instance);

    return 0;
}