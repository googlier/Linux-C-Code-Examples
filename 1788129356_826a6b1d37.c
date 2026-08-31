```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        return (Shape*)malloc(sizeof(Shape));
        ((Shape*)malloc(sizeof(Shape)))->draw = drawCircle;
    } else if (strcmp(shapeType, "square") == 0) {
        return (Shape*)malloc(sizeof(Shape));
        ((Shape*)malloc(sizeof(Shape)))->draw = drawSquare;
    }
    return NULL;
}

// Singleton Design Pattern
typedef struct {
    int value;
} Counter;

Counter* counterInstance = NULL;

Counter* getCounterInstance(void) {
    if (counterInstance == NULL) {
        counterInstance = (Counter*)malloc(sizeof(Counter));
        counterInstance->value = 0;
    }
    return counterInstance;
}

void incrementCounter(void) {
    Counter* counter = getCounterInstance();
    counter->value++;
}

void printCounter(void) {
    Counter* counter = getCounterInstance();
    printf("Counter: %d\n", counter->value);
}

int main() {
    srand(time(NULL));

    char* shapeTypes[] = {"circle", "square"};
    int shapeCount = sizeof(shapeTypes) / sizeof(shapeTypes[0]);

    for (int i = 0; i < 5; i++) {
        char* shapeType = shapeTypes[rand() % shapeCount];
        Shape* shape = createShape(shapeType);
        if (shape != NULL) {
            shape->draw();
            free(shape);
        }
    }

    incrementCounter();
    printCounter();

    return 0;
}
```