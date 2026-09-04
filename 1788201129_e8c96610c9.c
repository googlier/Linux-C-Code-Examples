#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int value);
} Observer;

typedef struct Subject {
    int value;
    Observer *observers[10];
    int observer_count;
} Subject;

void subject_attach(Subject *s, Observer *o) {
    s->observers[s->observer_count++] = o;
}

void subject_detach(Subject *s, Observer *o) {
    for (int i = 0; i < s->observer_count; i++) {
        if (s->observers[i] == o) {
            s->observers[i] = s->observers[s->observer_count - 1];
            s->observer_count--;
            break;
        }
    }
}

void subject_notify(Subject *s) {
    for (int i = 0; i < s->observer_count; i++) {
        s->observers[i]->update(s->value);
    }
}

void observer_update(int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));
    Subject subject;
    Observer observer = {observer_update};
    subject.value = 0;
    subject.observer_count = 0;

    subject_attach(&subject, &observer);

    for (int i = 0; i < 5; i++) {
        subject.value = rand() % 100;
        subject_notify(&subject);
        sleep(1);
    }

    subject_detach(&subject, &observer);

    return 0;
}