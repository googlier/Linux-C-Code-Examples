#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Observer Pattern
typedef struct Observer {
    int (*update)(struct Observer*);
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* head;
    int state;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void notify(Subject* subject) {
    Observer* observer = subject->head;
    while (observer) {
        observer->update(observer);
        observer = observer->next;
    }
}

int updateState(Observer* observer) {
    printf("Observer: State changed to %d\n", observer->next->state);
    return 0;
}

int main() {
    srand(time(NULL));

    Subject subject = {0};
    Observer observer1 = {updateState, NULL};
    Observer observer2 = {updateState, NULL};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    subject.state = rand() % 100;
    notify(&subject);

    return 0;
}