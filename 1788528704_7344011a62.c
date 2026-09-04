#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation
#define MAX_OBSERVERS 10

typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    int data;
    Observer observers[MAX_OBSERVERS];
    int observer_count;
} Subject;

void subject_attach(Subject *subject, Observer observer) {
    if (subject->observer_count < MAX_OBSERVERS) {
        subject->observers[subject->observer_count++] = observer;
    }
}

void subject_update(Subject *subject, int new_data) {
    subject->data = new_data;
    for (int i = 0; i < subject->observer_count; i++) {
        subject->observers[i].update(subject->data);
    }
}

void observer_update(int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(0));
    Subject subject = {0};
    Observer observer = {observer_update};

    subject_attach(&subject, observer);

    for (int i = 0; i < 5; i++) {
        int random_data = rand() % 100;
        subject_update(&subject, random_data);
    }

    return 0;
}