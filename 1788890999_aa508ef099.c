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
typedef struct {
    void (*update)(int);
} Observer;

typedef struct {
    Observer* observers[10];
    int count;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void notifyObservers(Subject* subject, int data) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(data);
    }
}

void updateObserver(int data) {
    printf("Data updated to: %d\n", data);
}

int main() {
    srand(time(NULL));
    Singleton* singletonInstance = getInstance();
    singletonInstance->data = rand() % 100;

    Subject subject;
    subject.count = 0;
    Observer observer = { updateObserver };
    addObserver(&subject, &observer);

    notifyObservers(&subject, singletonInstance->data);

    return 0;
}