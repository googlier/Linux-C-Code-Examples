#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

typedef void (*UpdateFunc)(Observer*);

struct Observer {
    UpdateFunc update;
};

struct Subject {
    Observer* observers[10];
    int count;
};

void addObserver(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void notifyObservers(Subject* subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(subject->observers[i]);
    }
}

// Problem: Implement a program that generates a random number and notifies observers when the number changes.

int main() {
    srand(time(NULL));

    Subject subject;
    subject.count = 0;

    Observer observer1 = { .update = NULL };
    Observer observer2 = { .update = NULL };

    observer1.update = (UpdateFunc)printf;
    observer2.update = (UpdateFunc)printf;

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    Singleton* instance = getInstance();
    printf("Initial Data: %d\n", instance->data);

    instance->data = rand() % 100;
    printf("Updated Data: %d\n", instance->data);

    notifyObservers(&subject);

    return 0;
}