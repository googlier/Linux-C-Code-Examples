#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getSingleton() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer Pattern
struct Observer {
    struct Observer* next;
    void (*update)(int);
};

struct Subject {
    struct Observer* head;
    void (*notify)(struct Subject*);
    void (*attach)(struct Subject*, struct Observer*);
    void (*detach)(struct Subject*, struct Observer*);
};

void Subject::notify(struct Subject* self) {
    struct Observer* current = self->head;
    while (current != NULL) {
        current->update(self->data);
        current = current->next;
    }
}

void Subject::attach(struct Subject* self, struct Observer* observer) {
    observer->next = self->head;
    self->head = observer;
}

void Subject::detach(struct Subject* self, struct Observer* observer) {
    struct Observer* current = self->head;
    struct Observer* previous = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                self->head = current->next;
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

// Main
int main() {
    srand(time(NULL));

    struct Subject* subject = (struct Subject*)malloc(sizeof(struct Subject));
    subject->head = NULL;
    subject->notify = &Subject::notify;
    subject->attach = &Subject::attach;
    subject->detach = &Subject::detach;

    struct Observer* observer1 = (struct Observer*)malloc(sizeof(struct Observer));
    observer1->update = [](int data) {
        printf("Observer 1: %d\n", data);
    };
    subject->attach(subject, observer1);

    struct Observer* observer2 = (struct Observer*)malloc(sizeof(struct Observer));
    observer2->update = [](int data) {
        printf("Observer 2: %d\n", data);
    };
    subject->attach(subject, observer2);

    struct Singleton* singleton = getSingleton();
    subject->data = singleton->data;
    subject->notify(subject);

    subject->detach(subject, observer1);

    subject->data = rand() % 100;
    subject->notify(subject);

    free(subject);
    free(observer1);
    free(observer2);
    free(singleton);

    return 0;
}