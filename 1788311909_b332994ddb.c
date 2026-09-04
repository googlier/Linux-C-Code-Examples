#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Design Pattern
struct Subject;
typedef void (*UpdateFunc)(struct Subject*);

struct Subject {
    UpdateFunc observers[10];
    int count;
};

void addObserver(struct Subject* subject, UpdateFunc observer) {
    if (subject->count < 10) {
        subject->observers[subject->count++] = observer;
    }
}

void notifyObservers(struct Subject* subject, int value) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i](subject, value);
    }
}

// Concrete Subject
struct ConcreteSubject {
    struct Subject subject;
    int state;
};

void updateState(struct ConcreteSubject* subject, int newState) {
    subject->state = newState;
    notifyObservers(&subject->subject, newState);
}

// Concrete Observer
void displayState(struct Subject* subject, int value) {
    printf("State changed to: %d\n", value);
}

int main() {
    srand(time(NULL));
    struct ConcreteSubject subject = {0};
    addObserver(&subject.subject, displayState);

    for (int i = 0; i < 5; i++) {
        updateState(&subject, rand() % 100);
        sleep(1);
    }

    return 0;
}