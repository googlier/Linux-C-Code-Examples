#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    Observer* next;
    void (*update)(Observer*);
};

struct Subject {
    Observer* observers;
    int data;
    void (*attach)(Subject*, Observer*);
    void (*detach)(Subject*, Observer*);
    void (*notify)(Subject*);
};

void Observer_update(Observer* o) {
    printf("Observer notified with data: %d\n", o->subject->data);
}

void Subject_attach(Subject* s, Observer* o) {
    o->next = s->observers;
    s->observers = o;
    o->subject = s;
}

void Subject_detach(Subject* s, Observer* o) {
    Observer* current = s->observers;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == o) {
            if (prev == NULL) {
                s->observers = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void Subject_notify(Subject* s) {
    Observer* current = s->observers;
    while (current != NULL) {
        current->update(current);
        current = current->next;
    }
}

int main() {
    srand(time(NULL));

    Subject* subject = malloc(sizeof(Subject));
    subject->observers = NULL;
    subject->data = 0;
    subject->attach = Subject_attach;
    subject->detach = Subject_detach;
    subject->notify = Subject_notify;

    Observer* observer1 = malloc(sizeof(Observer));
    observer1->update = Observer_update;
    observer1->next = NULL;

    Observer* observer2 = malloc(sizeof(Observer));
    observer2->update = Observer_update;
    observer2->next = NULL;

    subject->attach(subject, observer1);
    subject->attach(subject, observer2);

    for (int i = 0; i < 5; i++) {
        subject->data = rand() % 100;
        subject->notify(subject);
        sleep(1);
    }

    subject->detach(subject, observer1);
    subject->detach(subject, observer2);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}