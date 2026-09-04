#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* getShape(char shapeType[]) {
    if (shapeType == NULL) {
        return NULL;
    }
    if (strcmp(shapeType, "CIRCLE") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    char shapeType[10];
    strcpy(shapeType, "CIRCLE");
    Shape* shape1 = getShape(shapeType);
    shape1->draw();

    strcpy(shapeType, "SQUARE");
    Shape* shape2 = getShape(shapeType);
    shape2->draw();

    free(shape1);
    free(shape2);

    free(singleton);

    return 0;
}