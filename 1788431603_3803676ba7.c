#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

struct Subject {
    int state;
    Observer* head;
};

void notify(Subject* subject) {
    Observer* observer = subject->head;
    while (observer != NULL) {
        observer->update(observer, subject->state);
        observer = observer->next;
    }
}

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void update(Observer* observer, int state) {
    printf("Observer data: %d\n", state);
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observers[5];
    int i;

    for (i = 0; i < 5; i++) {
        observers[i].update = update;
        addObserver(&subject, &observers[i]);
    }

    subject.state = getInstance()->data;
    notify(&subject);

    return 0;
}