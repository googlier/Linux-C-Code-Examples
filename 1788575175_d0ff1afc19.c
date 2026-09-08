#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef void (*UpdateFunc)(int);

struct Observer {
    UpdateFunc update;
    Observer* next;
};

void addObserver(Observer** head, UpdateFunc func) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = func;
    newObserver->next = *head;
    *head = newObserver;
}

void notifyObservers(Observer* head, int value) {
    Observer* current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

// Subject
typedef struct Subject Subject;

struct Subject {
    Observer* observers;
    int value;
};

void subjectSetValue(Subject* subject, int value) {
    subject->value = value;
    notifyObservers(subject->observers, value);
}

// Singleton Pattern
typedef struct Singleton Singleton;

struct Singleton {
    int data;
    Singleton* instance;
};

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

int getSingletonData() {
    Singleton* instance = getInstance();
    return instance->data;
}

void setSingletonData(int data) {
    Singleton* instance = getInstance();
    instance->data = data;
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL, 0};
    Observer* observers = NULL;

    addObserver(&observers, [](int value) {
        printf("Observer 1: Value changed to %d\n", value);
    });
    addObserver(&observers, [](int value) {
        printf("Observer 2: Value changed to %d\n", value);
    });

    int randomValue = rand() % 100;
    subjectSetValue(&subject, randomValue);

    setSingletonData(randomValue);
    printf("Singleton Data: %d\n", getSingletonData());

    return 0;
}