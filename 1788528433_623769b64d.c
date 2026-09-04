#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = NULL;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle(struct Shape* shape) {
    printf("Drawing Circle\n");
}

void drawSquare(struct Shape* shape) {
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

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    Singleton* singleton = getInstance(randomData);
    printf("Singleton Data: %d\n", singleton->data);

    char* shapeType = (rand() % 2 == 0) ? "circle" : "square";
    Shape* shape = createShape(shapeType);
    shape->draw(shape);

    free(shape);
    return 0;
}