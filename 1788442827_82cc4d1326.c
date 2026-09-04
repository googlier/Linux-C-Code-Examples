#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(struct Observer*, int);
} Observer;

typedef struct Subject {
    Observer* observers;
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
            free(observer);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, rand() % 100);
        observer = observer->next;
    }
}

void update(Observer* observer, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.observers = NULL;
    subject.attach = attach;
    subject.detach = detach;
    subject.notify = notify;

    Observer observer1;
    observer1.next = NULL;
    observer1.update = update;

    Observer observer2;
    observer2.next = NULL;
    observer2.update = update;

    subject.attach(&subject, &observer1);
    subject.attach(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        subject.notify(&subject);
        sleep(1);
    }

    subject.detach(&subject, &observer1);
    subject.detach(&subject, &observer2);

    return 0;
}