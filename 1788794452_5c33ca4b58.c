#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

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

void notify(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject->state);
        current = current->next;
    }
}

void update(Observer* observer, int data) {
    printf("Observer updated with data: %d\n", data);
}

// Problem: Create a program that generates random numbers and notifies observers when the generated number is divisible by 5

int main() {
    srand(time(NULL));

    Subject subject;
    subject.state = 0;
    subject.observers = NULL;

    Observer observer;
    observer.update = update;
    observer.next = NULL;

    attach(&subject, &observer);

    for (int i = 0; i < 10; i++) {
        subject.state = rand() % 100;
        if (subject.state % 5 == 0) {
            notify(&subject);
        }
    }

    detach(&subject, &observer);

    return 0;
}