#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Creator {
    int (*create)();
} Creator;

typedef struct ConcreteCreator1 {
    int value;
} ConcreteCreator1;

typedef struct ConcreteCreator2 {
    int value;
} ConcreteCreator2;

int createConcreteCreator1() {
    ConcreteCreator1* creator = (ConcreteCreator1*)malloc(sizeof(ConcreteCreator1));
    creator->value = rand() % 100;
    return creator->value;
}

int createConcreteCreator2() {
    ConcreteCreator2* creator = (ConcreteCreator2*)malloc(sizeof(ConcreteCreator2));
    creator->value = rand() % 100;
    return creator->value;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Creator* creator1 = (Creator*)malloc(sizeof(Creator));
    creator1->create = createConcreteCreator1;
    Creator* creator2 = (Creator*)malloc(sizeof(Creator));
    creator2->create = createConcreteCreator2;

    printf("Creator 1 Value: %d\n", creator1->create());
    printf("Creator 2 Value: %d\n", creator2->create());

    return 0;
}