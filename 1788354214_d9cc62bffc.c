#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = rand();
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void addObserver(Observer* observer, Observer** head) {
    observer->next = *head;
    *head = observer;
}

void notifyObservers(int value, Observer* head) {
    Observer* current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

// Subject Design Pattern
typedef struct Subject {
    int state;
    Observer* observers;
} Subject;

void setState(Subject* subject, int state) {
    subject->state = state;
    notifyObservers(state, subject->observers);
}

int getState(Subject* subject) {
    return subject->state;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B: %d\n", value);
}

// Context Design Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int value) {
    if (context->strategy != NULL) {
        context->strategy->execute(value);
    }
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observer1 = {.update = printf, .next = NULL};
    Observer observer2 = {.update = printf, .next = NULL};

    addObserver(&observer1, &subject.observers);
    addObserver(&observer2, &subject.observers);

    setState(&subject, 10);

    Context context;
    Strategy strategy = {.execute = strategyA};
    setStrategy(&context, &strategy);

    executeStrategy(&context, subject.state);

    return 0;
}