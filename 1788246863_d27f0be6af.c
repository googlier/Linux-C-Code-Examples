#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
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
    while (current != NULL) {
        if (current == observer) {
            if (prev != NULL) {
                prev->next = current->next;
            } else {
                subject->head = current->next;
            }
            free(observer);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject *subject) {
    Observer *current = subject->head;
    while (current != NULL) {
        printf("Observer value: %d\n", current->value);
        current = current->next;
    }
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance(rand() % 100);

    Subject subject;
    subject.head = NULL;

    Observer *observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->value = rand() % 100;
    attach(&subject, observer1);

    Observer *observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->value = rand() % 100;
    attach(&subject, observer2);

    printf("Singleton value: %d\n", singleton->value);
    notify(&subject);

    detach(&subject, observer1);
    free(observer1);

    detach(&subject, observer2);
    free(observer2);

    return 0;
}