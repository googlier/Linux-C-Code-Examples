#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Observer Interface
typedef void (*Observer)(int);

// Subject
typedef struct {
    int value;
    Observer* observers;
    int count;
} Subject;

void subject_attach(Subject* s, Observer o) {
    s->observers[s->count++] = o;
}

void subject_notify(Subject* s) {
    for(int i = 0; i < s->count; i++) {
        s->observers[i](s->value);
    }
}

void subject_set_value(Subject* s, int value) {
    s->value = value;
    subject_notify(s);
}

// Concrete Observer
void observer_print(int value) {
    printf("Value changed to: %d\n", value);
}

// Concrete Subject
Subject* create_subject() {
    Subject* s = (Subject*)malloc(sizeof(Subject));
    s->value = 0;
    s->observers = (Observer*)malloc(MAX_NUM * sizeof(Observer));
    s->count = 0;
    return s;
}

int main() {
    srand(time(NULL));

    Subject* subject = create_subject();
    observer_print(subject->value);

    subject_attach(subject, observer_print);

    for(int i = 0; i < 5; i++) {
        int new_value = rand() % MAX_NUM;
        subject_set_value(subject, new_value);
    }

    free(subject->observers);
    free(subject);

    return 0;
}