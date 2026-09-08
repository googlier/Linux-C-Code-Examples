#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation

typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*);
    Subject* subject;
};

struct Subject {
    Observer* observers[10];
    int count;
    void (*attach)(Subject*, Observer*);
    void (*detach)(Subject*, Observer*);
    void (*notify)(Subject*);
};

void attach(Subject* self, Observer* observer) {
    self->observers[self->count++] = observer;
    observer->subject = self;
}

void detach(Subject* self, Observer* observer) {
    for (int i = 0; i < self->count; i++) {
        if (self->observers[i] == observer) {
            for (int j = i; j < self->count - 1; j++) {
                self->observers[j] = self->observers[j + 1];
            }
            self->count--;
            observer->subject = NULL;
            break;
        }
    }
}

void notify(Subject* self) {
    for (int i = 0; i < self->count; i++) {
        self->observers[i]->update(self->observers[i]);
    }
}

void update(Observer* self) {
    printf("Observer updated\n");
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.attach = attach;
    subject.detach = detach;
    subject.notify = notify;

    Observer observer1;
    Observer observer2;

    observer1.update = update;
    observer2.update = update;

    subject.attach(&subject, &observer1);
    subject.attach(&subject, &observer2);

    subject.notify(&subject);

    subject.detach(&subject, &observer1);

    subject.notify(&subject);

    return 0;
}