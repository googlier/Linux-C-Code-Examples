#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    int id;
    struct Observer* next;
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        printf("Observer %d received value %d\n", observer->id, subject->value);
        observer = observer->next;
    }
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void setStrategy(Strategy* strategy, int (*func)(int, int)) {
    strategy->execute = func;
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton* singleton = getInstance(rand() % 100);
    printf("Singleton value: %d\n", singleton->value);

    // Observer
    Subject subject = {0, NULL};
    Observer obs1 = {1, NULL};
    Observer obs2 = {2, NULL};
    attach(&subject, &obs1);
    attach(&subject, &obs2);
    subject.value = rand() % 100;
    notify(&subject);

    // Strategy
    Strategy strategy;
    setStrategy(&strategy, add);
    int result = strategy.execute(10, 5);
    printf("Strategy result (add): %d\n", result);
    setStrategy(&strategy, subtract);
    result = strategy.execute(10, 5);
    printf("Strategy result (subtract): %d\n", result);

    return 0;
}