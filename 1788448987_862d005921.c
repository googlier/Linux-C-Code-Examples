#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory design pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "rectangle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawRectangle;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Singleton* singletonInstance = getInstance();
    printf("Singleton value: %d\n", singletonInstance->value);

    Shape* circle = createShape("circle");
    circle->draw();
    free(circle);

    Shape* rectangle = createShape("rectangle");
    rectangle->draw();
    free(rectangle);

    return 0;
}