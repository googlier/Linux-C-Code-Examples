#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(void*);
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* observers;
    void (*attach)(Observer*);
    void (*detach)(Observer*);
    void (*notify)();
} Subject;

void attach(Observer* obs, Observer* list) {
    if (list == NULL) {
        obs->next = NULL;
    } else {
        while (list->next != NULL) {
            list = list->next;
        }
        list->next = obs;
    }
}

void detach(Observer* obs, Observer** list) {
    if (*list == obs) {
        *list = obs->next;
    } else {
        Observer* temp = *list;
        while (temp->next != obs) {
            temp = temp->next;
        }
        temp->next = obs->next;
    }
}

void notify(Subject* sub) {
    Observer* obs = sub->observers;
    while (obs != NULL) {
        obs->update(sub);
        obs = obs->next;
    }
}

void update(Observer* obs, void* data) {
    printf("Observer updated with data: %d\n", *(int*)data);
}

Subject subject = {NULL, attach, detach, notify};

int main() {
    srand(time(NULL));
    Observer observers[5];
    for (int i = 0; i < 5; i++) {
        observers[i].update = update;
        observers[i].next = NULL;
        subject.attach(&observers[i], subject.observers);
    }

    int data = rand() % 100;
    subject.notify();

    subject.detach(&observers[2], &subject.observers);

    data = rand() % 100;
    subject.notify();

    return 0;
}