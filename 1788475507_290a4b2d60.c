#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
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
    srand(time(0));

    // Singleton Example
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();
    printf("Singleton Value: %d\n", singleton1->value);
    if (singleton1 == singleton2) {
        printf("Both instances are the same\n");
    } else {
        printf("Instances are different\n");
    }

    // Factory Example
    char shapeType[20];
    printf("Enter shape type (circle/square): ");
    scanf("%s", shapeType);
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}