#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
#define MAX_OBSERVERS 10

typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer observers[MAX_OBSERVERS];
    int count;
    int state;
} Subject;

void addObserver(Subject *subject, Observer observer) {
    if (subject->count < MAX_OBSERVERS) {
        subject->observers[subject->count++] = observer;
    }
}

void notifyObservers(Subject *subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i].update(subject->state);
    }
}

void setState(Subject *subject, int state) {
    subject->state = state;
    notifyObservers(subject);
}

// State Pattern
typedef struct State {
    void (*handle)(Subject *);
} State;

typedef struct Context {
    State *currentState;
} Context;

void setState(Context *context, State *state) {
    context->currentState = state;
}

void contextHandle(Context *context) {
    context->currentState->handle(context);
}

State stateA = {
    .handle = (void (*)(Subject *))printf("State A\n")
};

State stateB = {
    .handle = (void (*)(Subject *))printf("State B\n")
};

int main() {
    srand(time(NULL));

    Subject subject = {0};
    Observer observerA = {.update = (void (*)(int))printf("Observer A: %d\n")};
    Observer observerB = {.update = (void (*)(int))printf("Observer B: %d\n")};

    addObserver(&subject, observerA);
    addObserver(&subject, observerB);

    Context context = {0};
    setState(&context, &stateA);
    contextHandle(&context);

    setState(&context, &stateB);
    contextHandle(&context);

    setState(&subject, 42);

    return 0;
}