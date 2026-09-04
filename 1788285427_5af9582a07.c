#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer Observer;
struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

typedef struct Subject {
    int value;
    Observer* head;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void notify(Subject* subject, int value) {
    subject->value = value;
    Observer* current = subject->head;
    while (current != NULL) {
        current->update(current, subject->value);
        current = current->next;
    }
}

void observerUpdate(Observer* observer, int value) {
    printf("Observer received: %d\n", value);
}

int main() {
    srand(time(0));
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->head = NULL;
    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer1->update = observerUpdate;
    observer2->update = observerUpdate;
    attach(subject, observer1);
    attach(subject, observer2);
    for (int i = 0; i < 5; i++) {
        int randomValue = rand() % 100;
        notify(subject, randomValue);
        sleep(1);
    }
    return 0;
}