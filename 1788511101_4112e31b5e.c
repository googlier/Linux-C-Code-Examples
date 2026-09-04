#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON

#ifdef SINGLETON
typedef struct {
    int value;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    instance.value = value;
    return &instance;
}
#endif

// Factory Pattern
typedef struct {
    void (*print)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "Circle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->print = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "Square") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->print = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

#ifdef SINGLETON
    Singleton* singletonInstance = getInstance(randomValue);
    printf("Singleton Value: %d\n", singletonInstance->value);
#endif

    char* shapes[] = {"Circle", "Square"};
    int shapeIndex = rand() % 2;
    Shape* shape = createShape(shapes[shapeIndex]);
    if (shape != NULL) {
        shape->print();
        free(shape);
    }

    return 0;
}