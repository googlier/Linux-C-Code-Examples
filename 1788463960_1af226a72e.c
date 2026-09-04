#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation
typedef struct Observer {
    struct Observer *next;
    void (*update)(struct Observer *, int);
} Observer;

typedef struct Subject {
    Observer *observers;
    void (*add_observer)(struct Subject *, struct Observer *);
    void (*remove_observer)(struct Subject *, struct Observer *);
    void (*notify_observers)(struct Subject *, int);
} Subject;

void add_observer(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void remove_observer(Subject *s, Observer *o) {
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
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify_observers(Subject *s, int data) {
    Observer *current = s->observers;
    while (current != NULL) {
        current->update(current, data);
        current = current->next;
    }
}

void update_observer(Observer *o, int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    Subject subject = {NULL};
    Observer observer1 = {NULL, update_observer};
    Observer observer2 = {NULL, update_observer};

    add_observer(&subject, &observer1);
    add_observer(&subject, &observer2);

    srand(time(NULL));
    int random_data = rand() % 100;
    notify_observers(&subject, random_data);

    remove_observer(&subject, &observer1);
    notify_observers(&subject, random_data);

    return 0;
}