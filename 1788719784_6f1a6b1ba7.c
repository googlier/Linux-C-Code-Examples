#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle() {
    printf("Drawing a circle\n");
}

void drawSquare() {
    printf("Drawing a square\n");
}

Shape* createShape(char* type) {
    if (strcmp(type, "circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(type, "square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Shape* shape = createShape("circle");
    shape->draw();

    Shape* shape2 = createShape("square");
    shape2->draw();

    free(shape);
    free(shape2);

    return 0;
}