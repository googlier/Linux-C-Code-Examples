#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->value);
        observer = observer->next;
    }
}

void updateValue(Observer *observer, int value) {
    printf("New Value: %d\n", value);
}

// Main Function
int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observer = {updateValue, NULL};

    attach(&subject, &observer);

    Singleton* singleton = getInstance();
    subject.value = singleton->value;
    notify(&subject);

    return 0;
}