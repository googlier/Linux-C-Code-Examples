#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.data = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    int (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

void notifyObservers(Observer* head, int newValue) {
    Observer* current = head;
    while (current != NULL) {
        current->update(current, newValue);
        current = current->next;
    }
}

// Subject Design Pattern
typedef struct Subject {
    int value;
    Observer* observers;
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
            break;
        }
        prev = current;
        current = current->next;
    }
}

void setValue(Subject* subject, int newValue) {
    subject->value = newValue;
    notifyObservers(subject->observers, newValue);
}

int update(Observer* observer, int newValue) {
    observer->data = newValue;
    printf("Observer data updated to: %d\n", observer->data);
    return 0;
}

int main() {
    srand(time(NULL));

    Subject* subject = malloc(sizeof(Subject));
    subject->value = 0;
    subject->observers = NULL;

    Observer* observer1 = malloc(sizeof(Observer));
    observer1->update = update;
    observer1->next = NULL;

    Observer* observer2 = malloc(sizeof(Observer));
    observer2->update = update;
    observer2->next = NULL;

    attach(subject, observer1);
    attach(subject, observer2);

    setValue(subject, getInstance()->data);

    detach(subject, observer1);
    setValue(subject, getInstance()->data);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}