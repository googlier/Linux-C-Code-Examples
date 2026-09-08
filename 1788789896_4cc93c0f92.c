#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

struct Subject {
    int state;
    Observer* observers;
};

void attach(Subject* s, Observer* o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject* s, Observer* o) {
    Observer* current = s->observers;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == o) {
            if (prev == NULL) {
                s->observers = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject* s) {
    Observer* current = s->observers;
    while (current != NULL) {
        current->update(current, s->state);
        current = current->next;
    }
}

void update_observer(Observer* o, int state) {
    printf("Observer received state: %d\n", state);
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};

    Observer observer1 = {update_observer, NULL};
    Observer observer2 = {update_observer, NULL};
    Observer observer3 = {update_observer, NULL};

    attach(&subject, &observer1);
    attach(&subject, &observer2);
    attach(&subject, &observer3);

    for (int i = 0; i < 5; i++) {
        subject.state = rand() % 100;
        notify(&subject);
        sleep(1);
    }

    detach(&subject, &observer1);
    detach(&subject, &observer2);
    detach(&subject, &observer3);

    return 0;
}