#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instance[instanceCount].data = rand() % 100;
        instance[instanceCount].count = 0;
        instanceCount++;
    }

    return &instance[0];
}

// Observer Design Pattern
typedef struct Observer {
    int (*update)(int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int data;
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* previous = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->observers = current->next;
            } else {
                previous->next = current->next;
            }
            return;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject->data);
        current = current->next;
    }
}

int updateData(int newData) {
    printf("Data updated: %d\n", newData);
    return newData;
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.data = 0;
    subject.observers = NULL;

    Observer observer1 = {updateData, NULL};
    Observer observer2 = {updateData, NULL};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    subject.data = rand() % 100;
    notify(&subject);

    detach(&subject, &observer1);

    subject.data = rand() % 100;
    notify(&subject);

    return 0;
}