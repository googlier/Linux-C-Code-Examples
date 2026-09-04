#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer *observers;
    void (*attach)(Observer*);
    void (*detach)(Observer*);
    void (*notify)(int);
} Subject;

void attach(Observer *obs, Subject *sub) {
    obs->next = sub->observers;
    sub->observers = obs;
}

void detach(Observer *obs, Subject *sub) {
    Observer *current = sub->observers;
    Observer *previous = NULL;
    while (current != NULL) {
        if (current == obs) {
            if (previous == NULL) {
                sub->observers = current->next;
            } else {
                previous->next = current->next;
            }
            break;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject *sub, int value) {
    Observer *current = sub->observers;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

void update(int value) {
    printf("Received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject sub;
    sub.observers = NULL;
    sub.attach = attach;
    sub.detach = detach;
    sub.notify = notify;

    Observer obs1;
    obs1.next = NULL;
    obs1.update = update;

    Observer obs2;
    obs2.next = NULL;
    obs2.update = update;

    sub.attach(&obs1, &sub);
    sub.attach(&obs2, &sub);

    for (int i = 0; i < 5; i++) {
        int value = rand() % 100;
        sub.notify(&sub, value);
        sleep(1);
    }

    sub.detach(&obs1, &sub);
    sub.detach(&obs2, &sub);

    return 0;
}