#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCE) {
        instanceCount++;
        instance.value = rand() % 100;
    }
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    int state;
    Observer* observers[10];
    int observerCount;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    if (subject->observerCount < 10) {
        subject->observers[subject->observerCount++] = observer;
    }
}

void notifyObservers(Subject* subject) {
    for (int i = 0; i < subject->observerCount; i++) {
        subject->observers[i]->update(subject->state);
    }
}

void update(Subject* subject, int value) {
    subject->state = value;
    notifyObservers(subject);
}

// Main Function
int main() {
    srand(time(NULL));

    Subject subject;
    subject.state = 0;
    subject.observerCount = 0;

    Observer observer1 = { .update = update };
    Observer observer2 = { .update = update };

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    subject.state = getInstance()->value;

    printf("Subject state: %d\n", subject.state);

    return 0;
}