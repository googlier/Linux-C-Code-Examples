#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    int value;
    struct Observer* next;
} Observer;

void notifyObservers(Observer* head, int newValue) {
    Observer* current = head;
    while (current != NULL) {
        current->value = newValue;
        current = current->next;
    }
}

// Subject Design Pattern
typedef struct Subject {
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    if (current == NULL) {
        subject->observers = observer;
    } else {
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            break;
        }
        prev = current;
        current = current->next;
    }
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.observers = NULL;

    Observer observer1;
    observer1.value = 0;
    attach(&subject, &observer1);

    Observer observer2;
    observer2.value = 0;
    attach(&subject, &observer2);

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    notifyObservers(subject.observers, singleton->data);

    printf("Observer1 Value: %d\n", observer1.value);
    printf("Observer2 Value: %d\n", observer2.value);

    detach(&subject, &observer1);
    detach(&subject, &observer2);

    return 0;
}