#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    int (*create)(void);
} Factory;

int createCircle(void) {
    return 1;
}

int createSquare(void) {
    return 2;
}

Factory circleFactory = {createCircle};
Factory squareFactory = {createSquare};

Factory* getFactory(int shape) {
    if (shape == 1) {
        return &circleFactory;
    } else if (shape == 2) {
        return &squareFactory;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int shape = rand() % 2 + 1;
    Factory* factory = getFactory(shape);
    if (factory != NULL) {
        int result = factory->create();
        printf("Created shape: %d\n", result);
    } else {
        printf("Invalid shape\n");
    }
    return 0;
}