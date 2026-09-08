#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* observer_update(void* observer, void* subject);
void* subject_register_observer(void* subject, void* observer);
void* subject_unregister_observer(void* subject, void* observer);
void* subject_notify_observers(void* subject);

typedef struct {
    void* (*update)(void*, void*);
} Observer;

typedef struct {
    Observer** observers;
    int count;
} Subject;

Subject* create_subject() {
    Subject* subject = malloc(sizeof(Subject));
    subject->observers = NULL;
    subject->count = 0;
    return subject;
}

void destroy_subject(Subject* subject) {
    free(subject->observers);
    free(subject);
}

void* subject_register_observer(void* subject, void* observer) {
    Subject* s = (Subject*)subject;
    s->count++;
    s->observers = realloc(s->observers, s->count * sizeof(Observer*));
    s->observers[s->count - 1] = observer;
    return subject;
}

void* subject_unregister_observer(void* subject, void* observer) {
    Subject* s = (Subject*)subject;
    for (int i = 0; i < s->count; i++) {
        if (s->observers[i] == observer) {
            s->observers[i] = s->observers[s->count - 1];
            s->count--;
            s->observers = realloc(s->observers, s->count * sizeof(Observer*));
            break;
        }
    }
    return subject;
}

void* subject_notify_observers(void* subject) {
    Subject* s = (Subject*)subject;
    for (int i = 0; i < s->count; i++) {
        s->observers[i]->update(s->observers[i], s);
    }
    return subject;
}

void* observer_update(void* observer, void* subject) {
    printf("Observer notified!\n");
    return observer;
}

int main() {
    srand(time(0));
    Subject* subject = create_subject();
    Observer* observer1 = malloc(sizeof(Observer));
    observer1->update = observer_update;
    Observer* observer2 = malloc(sizeof(Observer));
    observer2->update = observer_update;

    subject_register_observer(subject, observer1);
    subject_register_observer(subject, observer2);

    subject_notify_observers(subject);

    subject_unregister_observer(subject, observer1);

    subject_notify_observers(subject);

    destroy_subject(subject);
    free(observer1);
    free(observer2);

    return 0;
}