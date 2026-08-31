#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int value);
} Observer;

typedef struct Subject {
    Observer* observers;
    void (*attach)(Observer* observer);
    void (*detach)(Observer* observer);
    void (*notify)(int value);
} Subject;

void Observer_update(Observer* observer, int value) {
    printf("Observer received value: %d\n", value);
}

void Subject_attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void Subject_detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* previous = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->observers = current->next;
            } else {
                previous->next = current->next;
            }
            free(observer);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void Subject_notify(Subject* subject, int value) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(current, value);
        current = current->next;
    }
}

int main() {
    srand(time(NULL));
    Subject subject;
    subject.observers = NULL;
    subject.attach = Subject_attach;
    subject.detach = Subject_detach;
    subject.notify = Subject_notify;

    Observer observer1;
    observer1.update = Observer_update;
    subject.attach(&observer1);

    Observer observer2;
    observer2.update = Observer_update;
    subject.attach(&observer2);

    int randomValue = rand() % 100;
    subject.notify(&subject, randomValue);

    subject.detach(&observer1);
    subject.notify(&subject, randomValue + 10);

    return 0;
}