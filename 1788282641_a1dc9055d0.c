#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Observer Pattern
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

// Subject Pattern
typedef struct Subject {
    struct Observer* observers;
    void (*attach)(struct Subject*, struct Observer*);
    void (*detach)(struct Subject*, struct Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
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

void notify(Subject* subject) {
    notifyObservers(subject->observers);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL};
    Observer observer1 = {NULL, NULL};
    Observer observer2 = {NULL, NULL};

    observer1.update = (void (*)(struct Observer*))printf("Observer 1: %d\n", getInstance()->value);
    observer2.update = (void (*)(struct Observer*))printf("Observer 2: %d\n", getInstance()->value);

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    notify(&subject);

    detach(&subject, &observer1);

    notify(&subject);

    return 0;
}