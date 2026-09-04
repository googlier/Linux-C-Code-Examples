#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*print)(void);
} Shape;

void printCircle(void) {
    printf("Circle\n");
}

void printSquare(void) {
    printf("Square\n");
}

Shape* createShape(char* type) {
    if (strcmp(type, "Circle") == 0) {
        static Shape circle = {printCircle};
        return &circle;
    } else if (strcmp(type, "Square") == 0) {
        static Shape square = {printSquare};
        return &square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    char* shapeType = "Circle";
    Shape* shape = createShape(shapeType);
    if (shape) {
        shape->print();
    }

    return 0;
}