#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    Singleton* instance = getInstance();
    free(instance);
}

// Factory Design Pattern
typedef struct {
    int (*generateRandom)(void);
} Factory;

Factory* getFactory(int type) {
    static Factory factory1 = { .generateRandom = rand };
    static Factory factory2 = { .generateRandom = getInstance };
    if (type == 1) {
        return &factory1;
    } else {
        return &factory2;
    }
}

int main() {
    srand(time(NULL));
    
    Factory* factory = getFactory(1);
    int randomNumber = factory->generateRandom();
    
    printf("Random Number: %d\n", randomNumber);
    
    return 0;
}