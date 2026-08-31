#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instanceCount++;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

void displayUpdate(int data) {
    printf("Data updated: %d\n", data);
}

// Subject Class
typedef struct Subject {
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

int main() {
    srand(time(NULL));

    Subject subject;
    Observer observer = {displayUpdate};

    addObserver(&subject, &observer);

    Singleton* singleton = getInstance();
    notifyObservers(&subject, singleton->data);

    free(singleton);

    return 0;
}