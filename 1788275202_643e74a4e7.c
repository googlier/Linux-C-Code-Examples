#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)();
} Shape;

typedef struct {
    int radius;
} Circle;

typedef struct {
    int length;
    int width;
} Rectangle;

void createCircle() {
    Circle* circle = malloc(sizeof(Circle));
    circle->radius = rand() % 10;
    printf("Circle created with radius: %d\n", circle->radius);
    free(circle);
}

void createRectangle() {
    Rectangle* rectangle = malloc(sizeof(Rectangle));
    rectangle->length = rand() % 10;
    rectangle->width = rand() % 10;
    printf("Rectangle created with length: %d and width: %d\n", rectangle->length, rectangle->width);
    free(rectangle);
}

Shape shapes[2] = { { createCircle }, { createRectangle } };

// Command Pattern
typedef struct {
    void (*execute)();
} Command;

void executeRandomShape() {
    int choice = rand() % 2;
    shapes[choice].execute();
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Command command = { executeRandomShape };
    command.execute();

    return 0;
}