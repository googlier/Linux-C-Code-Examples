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
    void (*generate)(void);
} Shape;

void generateCircle(void) {
    printf("Circle generated\n");
}

void generateSquare(void) {
    printf("Square generated\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->generate = generateCircle;
        return shape;
    } else if (type == 'S') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->generate = generateSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    char type = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(type);
    if (shape) {
        shape->generate();
        free(shape);
    }

    return 0;
}