#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

void freeInstance() {
    Singleton *instance = getInstance();
    if (instance != NULL) {
        free(instance);
        instance->instance = NULL;
    }
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
}

Shape* getShape(char shapeType[]) {
    if (strcmp(shapeType, "CIRCLE") == 0) {
        Shape *shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        Shape *shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    } else {
        return NULL;
    }
}

void freeShape(Shape *shape) {
    if (shape != NULL) {
        free(shape);
    }
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    freeInstance();

    // Factory Pattern Usage
    char shapeType[10];
    printf("Enter shape type (CIRCLE/SQUARE): ");
    scanf("%s", shapeType);
    Shape *shape = getShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        freeShape(shape);
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}