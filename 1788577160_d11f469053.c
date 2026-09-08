#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton* getInstance()

typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

INSTANCE {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

Observer* head = NULL;

void addObserver(void (*update)(int)) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = head;
    head = newObserver;
}

void notifyObservers(int newData) {
    Observer* current = head;
    while (current != NULL) {
        current->update(newData);
        current = current->next;
    }
}

// Subject Design Pattern
typedef struct Subject {
    int data;
    void (*setData)(struct Subject*, int);
    void (*notify)(struct Subject*);
} Subject;

void setSubjectData(Subject* subject, int newData) {
    subject->data = newData;
    notifyObservers(newData);
}

void notifySubject(Subject* subject) {
    notifyObservers(subject->data);
}

int main() {
    srand(time(0));
    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->setData = setSubjectData;
    subject->notify = notifySubject;
    subject->data = 0;

    void updateObserver(int newData) {
        printf("Observer Updated: %d\n", newData);
    }

    addObserver(updateObserver);

    subject->setData(subject, 50);
    subject->setData(subject, 100);

    return 0;
}