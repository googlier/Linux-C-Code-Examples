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

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*);
    struct Observer* next;
} Observer;

void updateObserver(Observer* observer) {
    observer->update(observer);
}

void attach(Observer** head, Observer* observer) {
    observer->next = *head;
    *head = observer;
}

// Subject Interface
typedef struct Subject {
    void (*registerObserver)(struct Subject*, Observer*);
    void (*notifyObservers)(struct Subject*);
    void (*removeObserver)(struct Subject*, Observer*);
    Observer* observers;
} Subject;

void registerObserver(Subject* subject, Observer* observer) {
    attach(&subject->observers, observer);
}

void notifyObservers(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        updateObserver(current);
        current = current->next;
    }
}

void removeObserver(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* previous = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->observers = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = (void (*)(struct Observer*))printf;
    observer1->next = NULL;

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = (void (*)(struct Observer*))printf;
    observer2->next = NULL;

    Subject subject;
    subject.registerObserver = registerObserver;
    subject.notifyObservers = notifyObservers;
    subject.removeObserver = removeObserver;
    subject.observers = NULL;

    subject.registerObserver(&subject, observer1);
    subject.registerObserver(&subject, observer2);

    notifyObservers(&subject);

    subject.removeObserver(&subject, observer1);

    notifyObservers(&subject);

    free(observer1);
    free(observer2);

    return 0;
}