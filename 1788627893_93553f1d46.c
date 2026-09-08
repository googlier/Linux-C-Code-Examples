#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

struct Subject {
    int value;
    Observer* head;
};

void attach(Subject* s, Observer* o) {
    o->next = s->head;
    s->head = o;
}

void detach(Subject* s, Observer* o) {
    Observer* current = s->head;
    Observer* prev = NULL;

    while (current != NULL) {
        if (current == o) {
            if (prev == NULL) {
                s->head = current->next;
            } else {
                prev->next = current->next;
            }
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject* s) {
    Observer* current = s->head;
    while (current != NULL) {
        current->update(current, s->value);
        current = current->next;
    }
}

void updateValue(Observer* o, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observers[ARRAY_SIZE];

    for (int i = 0; i < ARRAY_SIZE; i++) {
        observers[i].update = updateValue;
        observers[i].next = NULL;
        attach(&subject, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        subject.value = rand() % 100;
        notify(&subject);
        sleep(1);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        detach(&subject, &observers[i]);
    }

    return 0;
}