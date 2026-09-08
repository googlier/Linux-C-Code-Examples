#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        if (instance != NULL) {
            *instance = rand() % 100;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Shape;

void Circle_create() {
    printf("Circle created\n");
}

void Square_create() {
    printf("Square created\n");
}

Shape* factoryMethod(const char* shapeType) {
    if (shapeType == NULL) {
        return NULL;
    }
    if (strcmp(shapeType, "Circle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->create = Circle_create;
        return shape;
    } else if (strcmp(shapeType, "Square") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->create = Square_create;
        return shape;
    }
    return NULL;
}

void freeShape(Shape* shape) {
    if (shape != NULL) {
        free(shape);
    }
}

int main() {
    srand(time(NULL));

    int* randomNumber = getInstance();
    printf("Random Number: %d\n", *randomNumber);
    freeInstance();

    const char* shapeType = (rand() % 2 == 0) ? "Circle" : "Square";
    Shape* shape = factoryMethod(shapeType);
    if (shape != NULL) {
        shape->create();
        freeShape(shape);
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}