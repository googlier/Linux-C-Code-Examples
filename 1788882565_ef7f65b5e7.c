#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

Observer* createObserver(void (*update)(int)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->next = NULL;
    observer->update = update;
    return observer;
}

void addObserver(Observer** head, Observer* observer) {
    observer->next = *head;
    *head = observer;
}

void notifyObservers(Observer* head, int value) {
    Observer* current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

// Subject Class
typedef struct {
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    addObserver(&subject->observers, observer);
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
            free(observer);
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer->update(0));
        observer = observer->next;
    }
}

// Main Function
int main() {
    srand(time(NULL));
    Subject subject;
    subject.observers = NULL;

    Observer* observer1 = createObserver((void (*)(int))printf);
    Observer* observer2 = createObserver((void (*)(int))puts);

    attach(&subject, observer1);
    attach(&subject, observer2);

    notify(&subject);

    detach(&subject, observer1);
    detach(&subject, observer2);

    return 0;
}