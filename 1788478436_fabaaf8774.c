#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    int (*update)(int);
    struct Observer *next;
} Observer;

void notifyObservers(Observer *head, int data) {
    Observer *temp = head;
    while (temp != NULL) {
        temp->update(data);
        temp = temp->next;
    }
}

// Subject Design Pattern
typedef struct Subject {
    int data;
    Observer *observers;
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject *subject, Observer *observer) {
    Observer *temp = subject->observers;
    Observer *prev = NULL;
    while (temp != NULL) {
        if (temp == observer) {
            if (prev == NULL) {
                subject->observers = temp->next;
            } else {
                prev->next = temp->next;
            }
            free(temp);
            break;
        }
        prev = temp;
        temp = temp->next;
    }
}

void setData(Subject *subject, int data) {
    subject->data = data;
    notifyObservers(subject->observers, data);
}

// Main Code
int main() {
    srand(time(0));

    Subject *subject = (Subject*)malloc(sizeof(Subject));
    subject->observers = NULL;

    Observer *observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = [](int data) {
        printf("Observer 1: %d\n", data);
        return 0;
    };
    observer1->next = NULL;

    Observer *observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = [](int data) {
        printf("Observer 2: %d\n", data);
        return 0;
    };
    observer2->next = NULL;

    attach(subject, observer1);
    attach(subject, observer2);

    for (int i = 0; i < SIZE; i++) {
        setData(subject, rand() % 100);
    }

    detach(subject, observer1);
    free(observer1);
    free(observer2);
    free(subject);

    return 0;
}