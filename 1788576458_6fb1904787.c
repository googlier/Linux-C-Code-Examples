#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

struct Subject {
    int value;
    Observer* observers;
};

void attach(Subject* s, Observer* o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject* s, Observer* o) {
    Observer* current = s->observers;
    Observer* prev = NULL;
    while (current) {
        if (current == o) {
            if (prev) prev->next = o->next;
            else s->observers = o->next;
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject* s) {
    Observer* current = s->observers;
    while (current) {
        current->update(current, s->value);
        current = current->next;
    }
}

void display_update(Observer* o, int value) {
    printf("Display updated: %d\n", value);
}

void alert_update(Observer* o, int value) {
    if (value > 5) {
        printf("Alert: Value is high - %d\n", value);
    }
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer display = {display_update, NULL};
    Observer alert = {alert_update, NULL};

    attach(&subject, &display);
    attach(&subject, &alert);

    for (int i = 0; i < SIZE; i++) {
        subject.value = rand() % 10;
        notify(&subject);
    }

    detach(&subject, &display);
    detach(&subject, &alert);

    return 0;
}