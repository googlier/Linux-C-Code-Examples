#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(void* observer);
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject* subject, Observer* observer) {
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

void notify(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer);
        observer = observer->next;
    }
}

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Problem: Implement a program that generates a random number and notifies observers when the number changes

// Observer implementation
void update(void* observer) {
    Singleton* singleton = getInstance();
    printf("Number changed to: %d\n", singleton->data);
}

// Subject implementation
Subject subject = { NULL };

int main() {
    srand(time(NULL));

    // Create observers
    Observer observer1 = { update, NULL };
    Observer observer2 = { update, NULL };

    // Attach observers
    attach(&subject, &observer1);
    attach(&subject, &observer2);

    // Generate random numbers and notify observers
    for (int i = 0; i < 10; i++) {
        Singleton* singleton = getInstance();
        singleton->data = rand() % 100;
        notify(&subject);
        sleep(1);
    }

    // Detach observers
    detach(&subject, &observer1);
    detach(&subject, &observer2);

    return 0;
}