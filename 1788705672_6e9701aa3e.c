#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*);
    struct Observer* next;
} Observer;

void notifyObservers(Observer* observer) {
    while (observer != NULL) {
        observer->update(observer);
        observer = observer->next;
    }
}

typedef struct Subject {
    int state;
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            return;
        }
        prev = current;
        current = current->next;
    }
}

void setSubjectState(Subject* subject, int state) {
    subject->state = state;
    notifyObservers(subject->observers);
}

// Concrete Observer
void update(Observer* observer) {
    printf("Observer updated with new state: %d\n", observer->state);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.observers = NULL;

    Observer observer1;
    observer1.update = update;
    observer1.state = 0;
    attach(&subject, &observer1);

    Observer observer2;
    observer2.update = update;
    observer2.state = 0;
    attach(&subject, &observer2);

    setSubjectState(&subject, rand() % 100);

    detach(&subject, &observer1);

    setSubjectState(&subject, rand() % 100);

    return 0;
}