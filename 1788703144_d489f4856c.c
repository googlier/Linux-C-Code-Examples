#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char* type) {
    if (strcmp(type, "circle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(type, "square") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(void) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % MAX;
    }
    return instance;
}

int main(void) {
    srand(time(NULL));

    char* shapeType = (rand() % 2 == 0) ? "circle" : "square";
    Shape* shape = createShape(shapeType);
    shape->draw();

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    free(shape);
    free(singleton);

    return 0;
}