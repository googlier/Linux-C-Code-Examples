#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES] = {{0}};
    static int count = 0;
    if (count < MAX_INSTANCES) {
        count++;
        return &instance[0];
    }
    return NULL;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(struct Observer*);
} Observer;

void addObserver(Observer** head, Observer* observer) {
    observer->next = *head;
    *head = observer;
}

void notifyObservers(Observer* head) {
    Observer* current = head;
    while (current) {
        current->update(current);
        current = current->next;
    }
}

// Subject Design Pattern
typedef struct Subject {
    Observer* observers;
    int data;
    void (*setData)(struct Subject*, int);
} Subject;

void subjectSetData(Subject* subject, int data) {
    subject->data = data;
    notifyObservers(subject->observers);
}

// Problem: Implement a simple counter that notifies observers when the count changes

int main() {
    srand(time(0));

    Subject counter = {NULL, 0, subjectSetData};
    Observer observer = {NULL, (void (*)(Observer*))printf};

    addObserver(&counter.observers, &observer);

    for (int i = 0; i < 10; i++) {
        counter.setData(&counter, rand() % 100);
        sleep(1);
    }

    return 0;
}