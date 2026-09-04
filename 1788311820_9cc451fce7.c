#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int state;
    Observer* observers;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer) {
        observer->update(observer, subject->state);
        observer = observer->next;
    }
}

void updateState(Subject* subject, int newState) {
    subject->state = newState;
    notifyObservers(subject);
}

// Usage
void observerUpdate(Observer* observer, int newState) {
    printf("Observer: State changed to %d\n", newState);
}

int main() {
    srand(time(0));
    Subject subject = {0, NULL};
    Observer observer1 = {observerUpdate, NULL};
    Observer observer2 = {observerUpdate, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    updateState(&subject, rand() % 100);
    updateState(&subject, rand() % 100);

    return 0;
}