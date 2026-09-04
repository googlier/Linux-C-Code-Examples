#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = rand();
        initialized = 1;
    }

    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*generateNumber)();
} NumberGenerator;

NumberGenerator* createGenerator(int type) {
    NumberGenerator* generator = (NumberGenerator*)malloc(sizeof(NumberGenerator));

    if (type == 1) {
        generator->generateNumber = rand;
    } else {
        generator->generateNumber = srand;
    }

    return generator;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    NumberGenerator* generator = createGenerator(1);
    printf("Random number: %d\n", generator->generateNumber());

    free(generator);

    return 0;
}