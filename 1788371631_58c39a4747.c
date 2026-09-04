#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
struct Shape {
    void (*draw)(struct Shape*);
};

void drawCircle(struct Shape* shape) {
    printf("Drawing a circle\n");
}

void drawSquare(struct Shape* shape) {
    printf("Drawing a square\n");
}

struct Shape* createShape(char* type) {
    struct Shape* shape = (struct Shape*)malloc(sizeof(struct Shape));
    if (strcmp(type, "circle") == 0) {
        shape->draw = drawCircle;
    } else if (strcmp(type, "square") == 0) {
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    struct Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Factory Pattern Usage
    struct Shape* shapes[2];
    shapes[0] = createShape("circle");
    shapes[1] = createShape("square");

    for (int i = 0; i < 2; i++) {
        shapes[i]->draw(shapes[i]);
    }

    // Clean up
    free(singletonInstance);
    free(shapes[0]);
    free(shapes[1]);

    return 0;
}