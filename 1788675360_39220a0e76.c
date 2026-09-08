#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer *, int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *observers;
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject *subject, Observer *observer) {
    Observer *current = subject->observers;
    Observer *prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject *subject) {
    Observer *current = subject->observers;
    while (current != NULL) {
        current->update(current, subject->data);
        current = current->next;
    }
}

// Concrete Observer
void update(Observer *observer, int data) {
    printf("Observer got data: %d\n", data);
}

// Subject
void setData(Subject *subject, int data) {
    subject->data = data;
    notify(subject);
}

int main() {
    srand(time(0));
    Subject subject = {0, NULL};
    Observer observers[5];
    for (int i = 0; i < 5; i++) {
        observers[i].update = update;
        observers[i].next = NULL;
        attach(&subject, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        setData(&subject, rand() % 100);
        sleep(1);
    }

    for (int i = 0; i < 5; i++) {
        detach(&subject, &observers[i]);
    }

    return 0;
}