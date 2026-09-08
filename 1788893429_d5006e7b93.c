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
    int value;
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
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(current, subject->value);
        current = current->next;
    }
}

void update(Observer* observer, int value) {
    printf("Observer received value: %d\n", value);
}

void set_value(Subject* subject, int value) {
    subject->value = value;
    notify(subject);
}

int main() {
    srand(time(NULL));

    Subject subject = { .observers = NULL, .value = 0, .attach = attach, .detach = detach, .notify = notify };
    Observer observers[5];

    for (int i = 0; i < 5; i++) {
        observers[i].update = update;
    }

    attach(&subject, &observers[0]);
    attach(&subject, &observers[1]);
    attach(&subject, &observers[2]);
    attach(&subject, &observers[3]);
    attach(&subject, &observers[4]);

    for (int i = 0; i < 10; i++) {
        set_value(&subject, rand() % 100);
        sleep(1);
    }

    detach(&subject, &observers[0]);
    detach(&subject, &observers[1]);
    detach(&subject, &observers[2]);
    detach(&subject, &observers[3]);
    detach(&subject, &observers[4]);

    return 0;
}