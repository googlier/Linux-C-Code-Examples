#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct _Singleton{
    int data;
    struct _Singleton *instance;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton *instance = NULL;
    if(instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = newData;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern

typedef struct _Observer {
    int value;
    struct _Observer *next;
} Observer;

typedef struct _Subject {
    Observer *head;
    void (*attach)(struct _Subject *, Observer *);
    void (*detach)(struct _Subject *, Observer *);
    void (*notify)(struct _Subject *);
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void detach(Subject *subject, Observer *observer) {
    Observer *current = subject->head;
    if(current == observer) {
        subject->head = current->next;
        return;
    }
    while(current->next != observer) {
        current = current->next;
    }
    current->next = observer->next;
}

void notify(Subject *subject) {
    Observer *observer = subject->head;
    while(observer != NULL) {
        printf("Observer value: %d\n", observer->value);
        observer = observer->next;
    }
}

int main() {
    srand(time(0));
    Singleton *singleton = getInstance(rand() % 100);
    printf("Singleton data: %d\n", singleton->data);

    Subject subject = {NULL, attach, detach, notify};

    Observer observer1 = {rand() % 100, NULL};
    Observer observer2 = {rand() % 100, NULL};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    subject.notify(&subject);

    detach(&subject, &observer1);

    subject.notify(&subject);

    return 0;
}