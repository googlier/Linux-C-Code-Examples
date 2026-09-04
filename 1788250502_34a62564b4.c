#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int created = 0;
    if (created < MAX_INSTANCES) {
        instance.data = rand() % 100;
        created++;
    }
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    int id;
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* head;
} Subject;

void notifyObservers(Subject* subject) {
    Observer* observer = subject->head;
    while (observer != NULL) {
        printf("Observer %d received update\n", observer->id);
        observer = observer->next;
    }
}

void attach(Subject* subject, Observer* observer) {
    if (subject->head == NULL) {
        subject->head = observer;
    } else {
        Observer* temp = subject->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = observer;
    }
}

// Problem: Implement a simple counter that uses the Singleton and Observer patterns
int main() {
    srand(time(NULL));

    Subject subject;
    subject.head = NULL;

    for (int i = 0; i < 5; i++) {
        Observer* observer = (Observer*)malloc(sizeof(Observer));
        observer->id = i;
        observer->next = NULL;
        attach(&subject, observer);
    }

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);
    notifyObservers(&subject);

    return 0;
}