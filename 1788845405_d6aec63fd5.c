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
        instance->data = 0;
    }
    return instance;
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

Shape* getShape(char* shapeType) {
    if (shapeType == NULL) {
        return NULL;
    }
    if (strcmp(shapeType, "CIRCLE") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(0));
    int choice = rand() % 3;
    
    // Use Singleton Pattern
    Singleton* singleton = getInstance();
    singleton->data = 42;
    printf("Singleton Data: %d\n", singleton->data);
    
    // Use Factory Pattern
    Shape* shape = NULL;
    if (choice == 0) {
        shape = getShape("CIRCLE");
    } else if (choice == 1) {
        shape = getShape("SQUARE");
    }
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }
    
    return 0;
}