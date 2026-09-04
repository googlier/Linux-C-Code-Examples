#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void);
    void (*set_data)(int);
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->data = 0;
        singleton_instance->get_data = (int (*)())(&singleton_instance->data);
        singleton_instance->set_data = (void (*)(int))(&singleton_instance->data);
    }
    return singleton_instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data + 10);
}

Strategy strategies[2] = {
    {strategyA},
    {strategyB}
};

// Factory Design Pattern
typedef struct {
    Strategy* (*create_strategy)(int);
} Factory;

Factory factory = {
    (Strategy* (*)(int))(&strategies)
};

Strategy* create_strategy(int type) {
    return factory.create_strategy(type);
}

int main() {
    srand(time(NULL));
    int type = rand() % 2;

    Strategy* strategy = create_strategy(type);
    strategy->execute(rand() % 100);

    Singleton* instance = get_singleton_instance();
    instance->set_data(rand() % 100);
    printf("Singleton Data: %d\n", instance->get_data());

    return 0;
}