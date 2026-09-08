#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory method implementation
typedef struct Shape {
    void (*draw)();
} Shape;

void drawCircle() {
    printf("Drawing a circle\n");
}

void drawSquare() {
    printf("Drawing a square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Using Singleton pattern
    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;
    printf("Singleton value: %d\n", singleton->value);

    // Using Factory method
    char* shapeType[] = {"circle", "square"};
    Shape* shape = createShape(shapeType[rand() % 2]);
    shape->draw();

    free(shape);

    return 0;
}