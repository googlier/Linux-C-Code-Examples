#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance[MAX_INSTANCE] = {NULL};
    if (instance[0] == NULL) {
        instance[0] = (Singleton *)malloc(sizeof(Singleton));
        instance[0]->data = rand() % 100;
    }
    return instance[0];
}

// Observer Design Pattern
typedef struct Observer {
    int (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int data;
    Observer* observers;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    if (subject->observers == NULL) {
        subject->observers = observer;
    } else {
        Observer* current = subject->observers;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void notifyObservers(Subject* subject, int newData) {
    subject->data = newData;
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(current, newData);
        current = current->next;
    }
}

int updateObserver(Observer* observer, int newData) {
    printf("Observer received new data: %d\n", newData);
    return newData;
}

int main() {
    srand(time(NULL));

    Subject* subject = (Subject *)malloc(sizeof(Subject));
    subject->observers = NULL;

    Observer* observer1 = (Observer *)malloc(sizeof(Observer));
    observer1->update = updateObserver;
    observer1->next = NULL;

    Observer* observer2 = (Observer *)malloc(sizeof(Observer));
    observer2->update = updateObserver;
    observer2->next = NULL;

    addObserver(subject, observer1);
    addObserver(subject, observer2);

    int randomData = rand() % 100;
    notifyObservers(subject, randomData);

    free(observer1);
    free(observer2);
    free(subject);

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}