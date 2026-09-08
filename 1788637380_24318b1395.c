#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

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

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    char* shapeType = "circle";
    if (rand() % 2 == 0) {
        shapeType = "square";
    }
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}