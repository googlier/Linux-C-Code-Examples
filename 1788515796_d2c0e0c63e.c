#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int state;
    Observer* observers;
} Subject;

void attach(Subject* s, Observer* o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject* s, Observer* o) {
    Observer* current = s->observers;
    Observer* previous = NULL;

    while (current != NULL) {
        if (current == o) {
            if (previous == NULL) {
                s->observers = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            return;
        }
        previous = current;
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

void update_display(Observer* o, int state) {
    printf("Display updated with state: %d\n", state);
}

void update_logger(Observer* o, int state) {
    printf("Log updated with state: %d\n", state);
}

int main() {
    srand(time(0));

    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->state = 0;
    subject->observers = NULL;

    Observer* display = (Observer*)malloc(sizeof(Observer));
    Observer* logger = (Observer*)malloc(sizeof(Observer));

    display->update = update_display;
    logger->update = update_logger;

    attach(subject, display);
    attach(subject, logger);

    for (int i = 0; i < 5; i++) {
        subject->state = rand() % 100;
        notify(subject);
        sleep(1);
    }

    detach(subject, display);
    detach(subject, logger);

    free(subject);
    free(display);
    free(logger);

    return 0;
}