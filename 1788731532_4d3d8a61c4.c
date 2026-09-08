#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern Implementation
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer *observers;
    int value;
} Subject;

void subject_attach(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void subject_detach(Subject *s, Observer *o) {
    Observer *current = s->observers;
    Observer *prev = NULL;

    if (current == o) {
        s->observers = current->next;
        return;
    }

    while (current != NULL && current != o) {
        prev = current;
        current = current->next;
    }

    if (current == o) {
        prev->next = current->next;
    }
}

void subject_notify(Subject *s) {
    Observer *current = s->observers;
    while (current != NULL) {
        current->update(s->value);
        current = current->next;
    }
}

void update_observer(int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL, 0};
    Observer observer1 = {NULL, update_observer};
    Observer observer2 = {NULL, update_observer};

    subject_attach(&subject, &observer1);
    subject_attach(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        subject.value = rand() % 100;
        subject_notify(&subject);
        sleep(1);
    }

    subject_detach(&subject, &observer1);
    subject_detach(&subject, &observer2);

    return 0;
}