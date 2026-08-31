#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(0));
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer* observers[MAX_INSTANCE];
    int count;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    if (subject->count < MAX_INSTANCE) {
        subject->observers[subject->count++] = observer;
    }
}

void removeObserver(Subject* subject, Observer* observer) {
    for (int i = 0; i < subject->count; i++) {
        if (subject->observers[i] == observer) {
            for (int j = i; j < subject->count - 1; j++) {
                subject->observers[j] = subject->observers[j + 1];
            }
            subject->count--;
            break;
        }
    }
}

void notifyObservers(Subject* subject, int data) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(data);
    }
}

void updateObserver(int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    Subject subject;
    subject.count = 0;

    Observer observer = { updateObserver };

    addObserver(&subject, &observer);

    Singleton* singleton = getInstance();
    notifyObservers(&subject, singleton->data);

    removeObserver(&subject, &observer);

    return 0;
}