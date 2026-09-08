#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton *instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

Observer *head = NULL;

void addObserver(Observer *observer) {
    observer->next = head;
    head = observer;
}

void notifyObservers(int data) {
    Observer *current = head;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

// Subject Pattern
typedef struct Subject {
    int data;
    Observer *observers;
} Subject;

void attach(Subject *subject, Observer *observer) {
    addObserver(observer);
}

void detach(Observer *observer) {
    Observer *current = head;
    Observer *prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                head = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void setSubjectData(Subject *subject, int data) {
    subject->data = data;
    notifyObservers(data);
}

// Main
int main() {
    srand(time(NULL));

    Subject subject = {0};
    Observer observer1 = {.update = printf, .next = NULL};
    Observer observer2 = {.update = printf, .next = NULL};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        setSubjectData(&subject, rand() % 100);
    }

    detach(&observer1);
    setSubjectData(&subject, rand() % 100);

    freeInstance();
    return 0;
}