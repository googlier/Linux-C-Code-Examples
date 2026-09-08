#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count == 0) {
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = 1;
    }
    return &instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*);
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* head;
    void (*attach)(struct Subject*, struct Observer*);
    void (*detach)(struct Subject*, struct Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* s, Observer* o) {
    o->next = s->head;
    s->head = o;
}

void detach(Subject* s, Observer* o) {
    Observer* current = s->head;
    Observer* previous = NULL;
    while (current != NULL) {
        if (current == o) {
            if (previous == NULL) {
                s->head = current->next;
            } else {
                previous->next = current->next;
            }
            break;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject* s) {
    Observer* current = s->head;
    while (current != NULL) {
        current->update(current);
        current = current->next;
    }
}

void update(Observer* o) {
    printf("Observer updated\n");
}

int main() {
    srand(time(NULL));

    Subject s;
    s.head = NULL;
    s.attach = attach;
    s.detach = detach;
    s.notify = notify;

    Observer o1, o2;
    o1.update = update;
    o2.update = update;

    s.attach(&s, &o1);
    s.attach(&s, &o2);

    Singleton* instance = getInstance();
    printf("Singleton data: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");

    s.notify(&s);

    return 0;
}