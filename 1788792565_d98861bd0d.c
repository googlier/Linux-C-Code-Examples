#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(struct Observer*);
} Observer;

void notifyObservers(Observer* head) {
    Observer* current = head;
    while (current != NULL) {
        current->update(current);
        current = current->next;
    }
}

// Subject Design Pattern
typedef struct Subject {
    Observer* observers;
    int state;
} Subject;

void attach(Subject* subject, Observer* observer) {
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
            return;
        }
        prev = current;
        current = current->next;
    }
}

void setState(Subject* subject, int newState) {
    subject->state = newState;
    notifyObservers(subject->observers);
}

void update(Observer* observer) {
    printf("Observer updated with value: %d\n", observer->instance->value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Observer observer1 = {NULL, update};
    Observer observer2 = {NULL, update};

    Subject subject = {NULL, 0};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    setState(&subject, 1);
    setState(&subject, 2);

    detach(&subject, &observer1);

    setState(&subject, 3);

    return 0;
}