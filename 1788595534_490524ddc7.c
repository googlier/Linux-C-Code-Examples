#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->instance = instance;
            instance->data = rand() % 100;
        }
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int data;
    Observer* observers;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(current, subject->data);
        current = current->next;
    }
}

void update(Observer* observer, int data) {
    printf("Observer received: %d\n", data);
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(struct Strategy*);
} Strategy;

typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute(context->strategy);
}

void strategyA(Strategy* strategy) {
    printf("Executing Strategy A\n");
}

void strategyB(Strategy* strategy) {
    printf("Executing Strategy B\n");
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Observer Pattern
    Subject subject = {0, NULL};
    Observer observer1 = {update, NULL};
    Observer observer2 = {update, NULL};
    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);
    subject.data = rand() % 100;
    notifyObservers(&subject);

    // Strategy Pattern
    Strategy strategyAImpl = {strategyA};
    Strategy strategyBImpl = {strategyB};
    Context context = {NULL};
    setStrategy(&context, &strategyAImpl);
    executeStrategy(&context);
    setStrategy(&context, &strategyBImpl);
    executeStrategy(&context);

    return 0;
}