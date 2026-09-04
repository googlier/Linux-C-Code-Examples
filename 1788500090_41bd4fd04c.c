#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    Observer* next;
    void (*update)(void* arg);
};

struct Subject {
    Observer* head;
    void (*attach)(Subject* self, Observer* observer);
    void (*detach)(Subject* self, Observer* observer);
    void (*notify)(Subject* self);
};

void attach(Subject* self, Observer* observer) {
    observer->next = self->head;
    self->head = observer;
}

void detach(Subject* self, Observer* observer) {
    Observer* current = self->head;
    Observer* previous = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                self->head = current->next;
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

void notify(Subject* self) {
    Observer* current = self->head;
    while (current != NULL) {
        current->update(self);
        current = current->next;
    }
}

void update(void* arg) {
    printf("Observer updated\n");
}

int main() {
    srand(time(NULL));

    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->head = NULL;
    subject->attach = attach;
    subject->detach = detach;
    subject->notify = notify;

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = update;

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = update;

    subject->attach(subject, observer1);
    subject->attach(subject, observer2);

    for (int i = 0; i < 5; i++) {
        subject->notify(subject);
        sleep(rand() % 2 + 1);
    }

    subject->detach(subject, observer1);
    subject->detach(subject, observer2);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}