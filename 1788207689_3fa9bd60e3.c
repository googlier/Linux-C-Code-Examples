#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % MAX;
        initialized = 1;
    }
    return &instance;
}

// Observer Pattern
typedef struct Observer Observer;
struct Observer {
    void (*update)(int);
    Observer* next;
};

void notifyObservers(Observer* observers, int newValue) {
    while (observers != NULL) {
        observers->update(newValue);
        observers = observers->next;
    }
}

// Subject Pattern
typedef struct Subject Subject;
struct Subject {
    int value;
    Observer* observers;
};

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void removeObserver(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void setValue(Subject* subject, int newValue) {
    subject->value = newValue;
    notifyObservers(subject->observers, newValue);
}

// Strategy Pattern
typedef struct Strategy Strategy;
typedef void (*StrategyFunc)(int);
struct Strategy {
    StrategyFunc func;
};

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->func(value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Subject subject = {0, NULL};
    Observer observer1 = {strategyA, NULL};
    Observer observer2 = {strategyB, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    setValue(&subject, 42);

    removeObserver(&subject, &observer1);

    setValue(&subject, 99);

    return 0;
}