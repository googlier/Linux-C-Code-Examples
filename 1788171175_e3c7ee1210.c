#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_OBJECTS] = {0};
    static int count = 0;
    if (count < MAX_OBJECTS) {
        instances[count].instance = NULL;
    }
    int index = rand() % MAX_OBJECTS;
    if (instances[index].instance == NULL) {
        instances[index].instance = &instances[index];
        instances[index].value = rand() % 100;
    }
    return instances[index].instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int x) {
    return x * x;
}

int strategyB(int x) {
    return x + x;
}

Strategy strategies[] = {strategyA, strategyB};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

void notifyObservers(int value) {
    static Observer *head = NULL;
    Observer *current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

void addObserver(void (*update)(int)) {
    Observer *newObserver = (Observer *)malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = NULL;
    if (head == NULL) {
        head = newObserver;
    } else {
        Observer *current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newObserver;
    }
}

void observerA(int value) {
    printf("Observer A: %d\n", value);
}

void observerB(int value) {
    printf("Observer B: %d\n");
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int choice = rand() % strategyCount;
    Strategy *strategy = &strategies[choice];
    int result = strategy->execute(singleton->value);
    printf("Strategy Result: %d\n", result);

    addObserver(observerA);
    addObserver(observerB);
    notifyObservers(result);

    return 0;
}