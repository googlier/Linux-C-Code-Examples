#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Observer Pattern Implementation
typedef struct Observer {
    void (*update)(void*);
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* observers;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject);
        observer = observer->next;
    }
}

// Strategy Pattern Implementation
typedef struct Strategy {
    void (*execute)(void*);
} Strategy;

void strategyA(void* data) {
    printf("Executing strategy A\n");
}

void strategyB(void* data) {
    printf("Executing strategy B\n");
}

// Context Pattern Implementation
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute(context);
    }
}

int main() {
    Subject subject;
    subject.observers = NULL;

    Observer observerA;
    observerA.update = (void (*)(void*))printf;
    addObserver(&subject, &observerA);

    Observer observerB;
    observerB.update = (void (*)(void*))printf;
    addObserver(&subject, &observerB);

    notifyObservers(&subject);

    Strategy strategyAInstance = {strategyA};
    Strategy strategyBInstance = {strategyB};

    Context context;
    context.strategy = NULL;

    setStrategy(&context, &strategyAInstance);
    executeStrategy(&context);

    setStrategy(&context, &strategyBInstance);
    executeStrategy(&context);

    return 0;
}