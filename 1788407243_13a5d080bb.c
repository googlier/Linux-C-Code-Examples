#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int data;
    Observer* observers;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* s, Observer* o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject* s, Observer* o) {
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

void notify(Subject* s) {
    Observer* current = s->observers;
    while (current != NULL) {
        current->update(current, s->data);
        current = current->next;
    }
}

void update(Observer* o, int data) {
    printf("Observer received: %d\n", data);
}

int main() {
    srand(time(0));

    Subject subject = {0, NULL, attach, detach, notify};
    Observer observer1 = {update, NULL};
    Observer observer2 = {update, NULL};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        subject.data = rand() % 100;
        notify(&subject);
    }

    detach(&subject, &observer1);
    notify(&subject);

    return 0;
}