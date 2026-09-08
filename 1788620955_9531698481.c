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

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Creator;

void createSingleton() {
    printf("Singleton Value: %d\n", getInstance()->value);
}

Creator* createFactory(char* type) {
    if (strcmp(type, "Singleton") == 0) {
        static Creator factory = {createSingleton};
        return &factory;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Creator* factory = createFactory("Singleton");
    if (factory != NULL) {
        factory->create();
    }
    return 0;
}