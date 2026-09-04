#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef void (*UpdateFunc)(Observer*);

typedef struct {
    UpdateFunc update;
} Observer;

typedef struct {
    Observer** observers;
    int count;
} Subject;

Subject subject;

void attach(Observer* observer) {
    subject.observers = realloc(subject.observers, (subject.count + 1) * sizeof(Observer*));
    subject.observers[subject.count++] = observer;
}

void notifyObservers() {
    for (int i = 0; i < subject.count; i++) {
        subject.observers[i]->update(subject.observers[i]);
    }
}

// Observer's Update Function
void update(Observer* observer) {
    Singleton* instance = getInstance();
    printf("Data updated to: %d\n", instance->data);
}

int main() {
    srand(time(0));

    Observer observer;
    observer.update = update;

    attach(&observer);

    for (int i = 0; i < 5; i++) {
        getInstance();
        notifyObservers();
    }

    return 0;
}