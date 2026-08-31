#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct {
    void (*make)(); 
} Factory;

void createCircle() {
    printf("Circle created\n");
}

void createSquare() {
    printf("Square created\n");
}

Factory circleFactory = {createCircle};
Factory squareFactory = {createSquare};

Factory* getFactory(char* shape) {
    if (strcmp(shape, "circle") == 0) return &circleFactory;
    if (strcmp(shape, "square") == 0) return &squareFactory;
    return NULL;
}

int main() {
    srand(time(0));
    char shapes[5][10] = {"circle", "square", "circle", "square", "circle"};
    Factory* factory;

    for (int i = 0; i < 5; i++) {
        factory = getFactory(shapes[i]);
        if (factory) factory->make();
    }

    return 0;
}