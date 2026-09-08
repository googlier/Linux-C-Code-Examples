#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int instances;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instances = 0;
    }
    instance->instances++;
    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Executing Strategy A with number: %d\n", num);
}

void strategyB(int num) {
    printf("Executing Strategy B with number: %d\n", num);
}

Strategy strategies[] = {strategyA, strategyB};

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

typedef void (*UpdateFn)(int, Observer*);

struct Observer {
    UpdateFn update;
    Observer* next;
};

struct Subject {
    int state;
    Observer* observers;
};

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->state, observer);
        observer = observer->next;
    }
}

void setState(Subject* subject, int state) {
    subject->state = state;
    notifyObservers(subject);
}

void updateObserver(int state, Observer* observer) {
    printf("Observer received state update: %d\n", state);
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    Strategy* strategy = &strategies[choice];

    Singleton* singleton = getInstance();
    printf("Singleton instance count: %d\n", singleton->instances);

    Subject subject = {0, NULL};
    Observer observer = {updateObserver, NULL};
    addObserver(&subject, &observer);

    setState(&subject, 42);

    strategy->execute(42);

    free(singleton);

    return 0;
}