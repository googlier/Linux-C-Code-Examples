#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

typedef void (*UpdateFunc)(void*, int);

struct Observer {
    UpdateFunc update;
    struct Observer* next;
};

struct Subject {
    int state;
    struct Observer* observers;
};

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject, subject->state);
        observer = observer->next;
    }
}

void setState(Subject* subject, int state) {
    subject->state = state;
    notifyObservers(subject);
}

// Problem: Implement a simple counter that uses the Singleton and Observer patterns
int main() {
    srand(time(NULL));

    Subject counter = {0, NULL};
    Observer observer = {NULL, NULL};

    // Create observer with update function
    observer.update = [](void* subject, int state) {
        printf("Counter value: %d\n", state);
    };

    // Add observer to the subject
    addObserver(&counter, &observer);

    // Simulate counter updates
    for (int i = 0; i < 10; i++) {
        setState(&counter, rand() % 100);
    }

    return 0;
}