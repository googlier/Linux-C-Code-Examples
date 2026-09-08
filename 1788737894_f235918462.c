#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int value;
    Observer* observers;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, subject->value);
        observer = observer->next;
    }
}

void updateObserver(Observer* observer, int value) {
    printf("Observer updated with value: %d\n", value);
}

// Problem: Implement a simple counter with an observer pattern

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observer1 = {updateObserver, NULL};
    Observer observer2 = {updateObserver, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        subject.value = rand() % 100;
        notifyObservers(&subject);
        sleep(1);
    }

    return 0;
}