#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(void*);
} Observer;

typedef struct Subject {
    Observer* observers[10];
    int count;
} Subject;

void Subject_attach(Subject* s, Observer* o) {
    s->observers[s->count++] = o;
}

void Subject_notify(Subject* s) {
    for (int i = 0; i < s->count; i++) {
        s->observers[i]->update(NULL);
    }
}

// Concrete Observer
void displayTime(void* context) {
    time_t now = time(NULL);
    printf("Current time: %s", ctime(&now));
}

// Concrete Subject
Subject clockSubject;

int main() {
    srand(time(NULL));
    Subject_attach(&clockSubject, &(Observer){.update = displayTime});

    while (1) {
        Subject_notify(&clockSubject);
        sleep(rand() % 2 + 1);
    }

    return 0;
}