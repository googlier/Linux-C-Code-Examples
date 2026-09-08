#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
        srand(time(NULL));
    }
    return rand() % 100;
}

// Factory Pattern
typedef struct {
    int (*create)();
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = getInstance;
    return factory;
}

int main() {
    Factory* factory = createFactory();
    int randomNumber = factory->create();
    printf("Random Number: %d\n", randomNumber);
    free(factory);
    return 0;
}