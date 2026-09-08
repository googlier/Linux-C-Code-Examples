#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Observer Pattern Implementation
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void notifyObservers(Observer* observers, int data) {
    Observer* current = observers;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

void addObserver(Observer* observers, void (*update)(int)) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = observers;
}

// Strategy Pattern Implementation
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

// Context Pattern Implementation
typedef struct Context {
    Strategy* strategy;
    int data;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute(context->data);
    }
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    Singleton* singleton = getInstance(data);
    printf("Singleton data: %d\n", singleton->data);

    Observer* observers = NULL;
    addObserver(observers, (void (*)(int))printf);
    addObserver(observers, (void (*)(int))printf);
    notifyObservers(observers, data);

    Strategy* strategy = (rand() % 2 == 0) ? strategyA : strategyB;
    Context context;
    context.data = data;
    setStrategy(&context, strategy);
    executeStrategy(&context);

    return 0;
}