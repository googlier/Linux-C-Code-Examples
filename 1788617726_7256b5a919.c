#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer *head;
    void (*attach)(Observer*, struct Subject*);
    void (*detach)(Observer*, struct Subject*);
    void (*notify)(struct Subject*);
    int state;
} Subject;

void attach(Observer *observer, Subject *subject) {
    observer->next = subject->head;
    subject->head = observer;
}

void detach(Observer *observer, Subject *subject) {
    Observer *current = subject->head;
    Observer *prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject *subject) {
    Observer *current = subject->head;
    while (current != NULL) {
        current->update(subject->state);
        current = current->next;
    }
}

// Subject implementation
Subject subject = {NULL, attach, detach, notify, 0};

// Observer implementation
void update(Observer *observer, int state) {
    printf("Observer received update with state: %d\n", state);
}

int main() {
    srand(time(NULL));

    Observer observer1 = {NULL, update};
    Observer observer2 = {NULL, update};

    attach(&observer1, &subject);
    attach(&observer2, &subject);

    for (int i = 0; i < 5; i++) {
        subject.state = rand() % 100;
        notify(&subject);
        sleep(1);
    }

    detach(&observer1, &subject);
    detach(&observer2, &subject);

    return 0;
}