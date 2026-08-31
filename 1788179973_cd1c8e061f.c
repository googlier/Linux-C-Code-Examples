#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    struct Singleton* instances[MAX_INSTANCES];
    int count;
} Singleton;

Singleton* getSingletonInstance(int value) {
    static Singleton instance = {0};
    if (instance.count >= MAX_INSTANCES) {
        printf("Cannot create more instances\n");
        return NULL;
    }
    if (instance.count == 0) {
        instance.value = value;
        instance.instances[instance.count] = &instance;
        instance.count++;
        return &instance;
    }
    instance.instances[instance.count] = &instance;
    instance.count++;
    return &instance;
}

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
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
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* singletonInstance = getSingletonInstance(randomValue);
    printf("Singleton Instance Value: %d\n", singletonInstance->value);

    char* shapes[] = {"circle", "square"};
    int shapeCount = sizeof(shapes) / sizeof(shapes[0]);
    int randomShapeIndex = rand() % shapeCount;
    Shape* shape = createShape(shapes[randomShapeIndex]);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}