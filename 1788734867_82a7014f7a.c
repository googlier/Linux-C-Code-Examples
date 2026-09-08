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

void removeObserver(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* previous = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->observers = current->next;
            } else {
                previous->next = current->next;
            }
            break;
        }
        previous = current;
        current = current->next;
    }
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, subject->value);
        observer = observer->next;
    }
}

void updateObserver(Observer* observer, int value) {
    printf("Observer received: %d\n", value);
}

// Problem: Create a program that updates multiple observers when the value of a subject changes
int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};

    Observer observer1 = {updateObserver, NULL};
    Observer observer2 = {updateObserver, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    for (int i = 0; i < 10; i++) {
        subject.value = rand() % 100;
        notifyObservers(&subject);
    }

    removeObserver(&subject, &observer1);
    removeObserver(&subject, &observer2);

    return 0;
}