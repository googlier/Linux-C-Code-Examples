#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

// Observer pattern
typedef struct Observer {
    void (*update)(void* context);
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* observers;
    void (*attach)(struct Subject* self, Observer* observer);
    void (*detach)(struct Subject* self, Observer* observer);
    void (*notify)(struct Subject* self);
} Subject;

void attach(Subject* self, Observer* observer) {
    observer->next = self->observers;
    self->observers = observer;
}

void detach(Subject* self, Observer* observer) {
    Observer* current = self->observers;
    Observer* previous = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                self->observers = current->next;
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
    Observer* observer = self->observers;
    while (observer != NULL) {
        observer->update(self);
        observer = observer->next;
    }
}

// Subject implementation
typedef struct ConcreteSubject {
    Subject subject;
    int data;
} ConcreteSubject;

void update(void* context) {
    ConcreteSubject* cs = (ConcreteSubject*)context;
    printf("Data changed to: %d\n", cs->data);
}

void ConcreteSubject_init(ConcreteSubject* self, int initial_data) {
    self->data = initial_data;
    self->subject.attach = attach;
    self->subject.detach = detach;
    self->subject.notify = notify;
}

// Main function
int main() {
    srand(time(NULL));
    ConcreteSubject cs;
    ConcreteSubject_init(&cs, 0);
    Observer* obs1 = (Observer*)malloc(sizeof(Observer));
    obs1->update = update;
    obs1->next = NULL;
    cs.subject.attach(&cs.subject, obs1);
    Observer* obs2 = (Observer*)malloc(sizeof(Observer));
    obs2->update = update;
    obs2->next = NULL;
    cs.subject.attach(&cs.subject, obs2);

    for (int i = 0; i < 5; i++) {
        cs.data = rand() % 100;
        cs.subject.notify(&cs.subject);
        sleep(1);
    }

    cs.subject.detach(&cs.subject, obs1);
    cs.subject.detach(&cs.subject, obs2);

    free(obs1);
    free(obs2);

    return 0;
}