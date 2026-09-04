#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int type;
} Shape;

Shape* createShape(int type) {
    if (type == 1) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->type = 1;
        return circle;
    } else if (type == 2) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->type = 2;
        return square;
    }
    return NULL;
}

void destroyShape(Shape* shape) {
    free(shape);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    Shape* shape1 = createShape(1);
    Shape* shape2 = createShape(2);

    if (shape1->type == 1) {
        printf("Shape 1 is a Circle\n");
    }
    if (shape2->type == 2) {
        printf("Shape 2 is a Square\n");
    }

    destroyShape(shape1);
    destroyShape(shape2);

    return 0;
}