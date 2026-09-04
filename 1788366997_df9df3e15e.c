#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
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
    Observer* current = subject->observers;
    while (current) {
        current->update(current, subject->state);
        current = current->next;
    }
}

void subjectStateChange(Subject* subject, int newState) {
    subject->state = newState;
    notifyObservers(subject);
}

void observerUpdate(Observer* observer, int state) {
    printf("Observer received state: %d\n", state);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.state = 0;
    subject.observers = NULL;

    Observer observer1;
    observer1.update = observerUpdate;
    Observer observer2;
    observer2.update = observerUpdate;

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        int newState = rand() % 100;
        subjectStateChange(&subject, newState);
        sleep(1);
    }

    return 0;
}