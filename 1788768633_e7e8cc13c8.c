#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->value = rand() % 100;
    }
    return instance[0];
}

// Factory Pattern
typedef struct {
    void (*create)();
} Factory;

Factory* createFactory(int type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (type == 1) {
        factory->create = []() {
            printf("Creating Circle\n");
        };
    } else if (type == 2) {
        factory->create = []() {
            printf("Creating Square\n");
        };
    }
    return factory;
}

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

// Observer Pattern
typedef struct {
    void (*update)();
    void (*subscribe)();
    void (*unsubscribe)();
} Observer;

void update(Observer* observer) {
    printf("Observer updated\n");
}

void subscribe(Observer* observer) {
    printf("Observer subscribed\n");
}

void unsubscribe(Observer* observer) {
    printf("Observer unsubscribed\n");
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Factory* factory = createFactory(rand() % 2 + 1);
    factory->create();

    Strategy* strategy = (rand() % 2 == 0) ? &strategyA : &strategyB;
    strategy->execute();

    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->update = update;
    observer->subscribe = subscribe;
    observer->unsubscribe = unsubscribe;

    observer->subscribe();
    observer->update();
    observer->unsubscribe();

    free(singleton);
    free(factory);
    free(observer);

    return 0;
}