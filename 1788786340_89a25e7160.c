#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Interface
typedef struct Observer {
    void (*update)(void*, int);
} Observer;

// Subject Class
typedef struct Subject {
    Observer* observers[10];
    int numObservers;
    int state;
} Subject;

void Subject_addObserver(Subject* subject, Observer* observer) {
    subject->observers[subject->numObservers++] = observer;
}

void Subject_setState(Subject* subject, int newState) {
    subject->state = newState;
    for (int i = 0; i < subject->numObservers; i++) {
        subject->observers[i]->update(subject, newState);
    }
}

// Concrete Observer
typedef struct ConcreteObserver {
    int id;
} ConcreteObserver;

void ConcreteObserver_update(void* context, int state) {
    ConcreteObserver* observer = (ConcreteObserver*)context;
    printf("Observer %d received state: %d\n", observer->id, state);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.numObservers = 0;
    subject.state = 0;

    ConcreteObserver observer1 = {1};
    ConcreteObserver observer2 = {2};

    Subject_addObserver(&subject, (Observer*)&observer1);
    Subject_addObserver(&subject, (Observer*)&observer2);

    int randomState = rand() % 100;
    Subject_setState(&subject, randomState);

    return 0;
}