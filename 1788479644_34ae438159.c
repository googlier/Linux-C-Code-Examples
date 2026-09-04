#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Observer Pattern
typedef struct Observer {
    int *data;
    int size;
    struct Observer *next;
} Observer;

typedef struct Subject {
    int *data;
    int size;
    Observer *observers;
} Subject;

void attach(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *prev = NULL;
    while (current != NULL) {
        if (current == o) {
            if (prev == NULL) {
                s->observers = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject *s) {
    Observer *current = s->observers;
    while (current != NULL) {
        for (int i = 0; i < s->size; i++) {
            current->data[i] = s->data[i];
        }
        current = current->next;
    }
}

void update(Subject *s, int value) {
    s->data[s->size++] = value;
    notify(s);
}

int main() {
    srand(time(NULL));
    Subject s = { .data = malloc(MAX_SIZE * sizeof(int)), .size = 0, .observers = NULL };
    Observer o1 = { .data = malloc(MAX_SIZE * sizeof(int)), .size = 0, .next = NULL };
    Observer o2 = { .data = malloc(MAX_SIZE * sizeof(int)), .size = 0, .next = NULL };

    attach(&s, &o1);
    attach(&s, &o2);

    for (int i = 0; i < 5; i++) {
        update(&s, rand() % 100);
        printf("Subject data: %d\n", s.data[i]);
        printf("Observer 1 data: %d\n", o1.data[i]);
        printf("Observer 2 data: %d\n", o2.data[i]);
    }

    detach(&s, &o1);
    detach(&s, &o2);

    free(s.data);
    free(o1.data);
    free(o2.data);

    return 0;
}