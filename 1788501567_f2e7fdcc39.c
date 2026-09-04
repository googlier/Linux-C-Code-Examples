#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    int value;
    struct Observer *next;
} Observer;

typedef struct Subject {
    Observer *head;
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void detach(Subject *subject, Observer *observer) {
    Observer *current = subject->head;
    Observer *prev = NULL;

    if (current->value == observer->value) {
        subject->head = current->next;
        free(current);
        return;
    }

    while (current != NULL && current->value != observer->value) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) return;

    prev->next = current->next;
    free(current);
}

void notify(Subject *subject) {
    Observer *current = subject->head;
    while (current != NULL) {
        current->value++;
        current = current->next;
    }
}

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;

    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }

    return instance;
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.head = NULL;

    for (int i = 0; i < 5; i++) {
        Observer *observer = (Observer*)malloc(sizeof(Observer));
        observer->value = rand() % 100;
        attach(&subject, observer);
    }

    notify(&subject);

    Observer *current = subject.head;
    while (current != NULL) {
        printf("Observer value: %d\n", current->value);
        current = current->next;
    }

    Singleton *singleton = getInstance();
    singleton->data = 42;
    printf("Singleton data: %d\n", singleton->data);

    current = subject.head;
    while (current != NULL) {
        Observer *next = current->next;
        free(current);
        current = next;
    }

    return 0;
}