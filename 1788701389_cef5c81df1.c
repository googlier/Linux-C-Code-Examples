#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = 42; // Example value
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createSingleton() {
    getInstance();
}

Factory factory = {createSingleton};

// Observer Design Pattern
typedef struct {
    void (*update)(int);
} Observer;

void notifyObservers(int value) {
    // Simulate observer update
    printf("Observer updated with value: %d\n", value);
}

// Subject Design Pattern
typedef struct {
    Observer* observers[MAX_SIZE];
    int count;
    int value;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    if (subject->count < MAX_SIZE) {
        subject->observers[subject->count++] = observer;
    }
}

void setValue(Subject* subject, int value) {
    subject->value = value;
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(value);
    }
}

int main() {
    Subject subject = {0};
    Observer observer = {notifyObservers};

    addObserver(&subject, &observer);

    setValue(&subject, 100);

    return 0;
}