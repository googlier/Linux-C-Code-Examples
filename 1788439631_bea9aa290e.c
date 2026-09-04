#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Observer pattern implementation
#define MAX_OBSERVERS 5

typedef struct Observer {
    void (*update)(int value);
} Observer;

typedef struct Subject {
    Observer observers[MAX_OBSERVERS];
    int num_observers;
    int value;
} Subject;

void add_observer(Subject *s, Observer o) {
    if (s->num_observers < MAX_OBSERVERS) {
        s->observers[s->num_observers++] = o;
    }
}

void notify_observers(Subject *s) {
    for (int i = 0; i < s->num_observers; i++) {
        s->observers[i].update(s->value);
    }
}

void update_subject(Subject *s, int value) {
    s->value = value;
    notify_observers(s);
}

void print_value(int value) {
    printf("Current value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {0};
    Observer observers[MAX_OBSERVERS];

    for (int i = 0; i < MAX_OBSERVERS; i++) {
        observers[i].update = print_value;
        add_observer(&subject, observers[i]);
    }

    for (int i = 0; i < 5; i++) {
        update_subject(&subject, rand() % 100);
        sleep(1);
    }

    return 0;
}