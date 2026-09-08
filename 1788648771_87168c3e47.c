#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int count;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES] = {0};
    if (instances[0].instance_count >= MAX_INSTANCES) {
        return NULL;
    }
    instances[0].data = rand() % 100;
    instances[0].count = 0;
    instances[0].instance_count++;
    return &instances[0];
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createObject(void) {
    Singleton* instance = getInstance();
    if (instance != NULL) {
        instance->count++;
    }
}

Factory factory = {createObject};

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(int);
    Observer* next;
};

struct Subject {
    int data;
    Observer* observers;
};

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->data);
        observer = observer->next;
    }
}

void updateObserver(int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(NULL));

    Factory* factoryPtr = &factory;
    factoryPtr->create();

    Subject subject = {rand() % 100, NULL};
    Observer observer = {updateObserver, NULL};
    addObserver(&subject, &observer);

    subject.data = rand() % 100;
    notifyObservers(&subject);

    return 0;
}