#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(void*);
} Observer;

typedef struct Subject {
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* self, Observer* observer) {
    self->observers = realloc(self->observers, sizeof(Observer*) * (self->count + 1));
    self->observers[self->count++] = observer;
}

void detach(Subject* self, Observer* observer) {
    for (int i = 0; i < self->count; i++) {
        if (self->observers[i] == observer) {
            for (int j = i; j < self->count - 1; j++) {
                self->observers[j] = self->observers[j + 1];
            }
            self->observers = realloc(self->observers, sizeof(Observer*) * (self->count - 1));
            self->count--;
            break;
        }
    }
}

void notify(Subject* self) {
    for (int i = 0; i < self->count; i++) {
        self->observers[i].update(self);
    }
}

// Random Number Generator
void update(void* subject) {
    Subject* self = (Subject*)subject;
    srand(time(NULL));
    int randomNumber = rand() % 100;
    printf("Random Number Generated: %d\n", randomNumber);
}

int main() {
    Subject subject = { .attach = attach, .detach = detach, .notify = notify };
    Observer observer = { .update = update };
    subject.attach(&subject, &observer);
    subject.notify(&subject);
    return 0;
}