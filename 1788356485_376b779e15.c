#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void draw(void) {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Square {
    void draw(void) {
        printf("Drawing Square\n");
    }
} Square;

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "Circle") == 0) {
        return (Shape*)malloc(sizeof(Circle));
    } else if (strcmp(shapeType, "Square") == 0) {
        return (Shape*)malloc(sizeof(Square));
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Usage
    Shape* shape = NULL;
    int randomShape = rand() % 2;
    if (randomShape == 0) {
        shape = (Shape*)createShape("Circle");
    } else {
        shape = (Shape*)createShape("Square");
    }
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}