#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

void notifyObservers(Observer *head, int data) {
    Observer *current = head;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

// Subject Pattern
typedef struct Subject {
    Observer *head;
    int value;
} Subject;

void attach(Subject *subject, Observer *observer) {
    if (subject->head == NULL) {
        subject->head = observer;
    } else {
        Observer *current = subject->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void setValue(Subject *subject, int value) {
    subject->value = value;
    notifyObservers(subject->head, value);
}

// Main function
int main() {
    srand(time(NULL));

    Subject *subject = (Subject*)malloc(sizeof(Subject));
    subject->head = NULL;

    Observer *observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = (void (*)(int))printf;
    observer1->next = NULL;

    Observer *observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = (void (*)(int))printf;
    observer2->next = NULL;

    attach(subject, observer1);
    attach(subject, observer2);

    for (int i = 0; i < SIZE; i++) {
        setValue(subject, rand() % 100);
    }

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}