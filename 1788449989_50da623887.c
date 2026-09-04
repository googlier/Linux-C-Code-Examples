#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand();
        initialized = 1;
    }
    return &instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void addObserver(Observer** head, Observer* observer) {
    observer->next = *head;
    *head = observer;
}

void notifyObservers(Observer* head, int newValue) {
    while (head) {
        head->update(newValue);
        head = head->next;
    }
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Observer* observers = NULL;
    Observer observer1 = {.update = printf, .next = NULL};
    Observer observer2 = {.update = puts, .next = NULL};

    addObserver(&observers, &observer1);
    addObserver(&observers, &observer2);

    notifyObservers(observers, singleton->value);

    Strategy strategies[2] = {{.execute = strategyA}, {.execute = strategyB}};
    int strategyIndex = rand() % 2;
    executeStrategy(&strategies[strategyIndex], singleton->value);

    return 0;
}