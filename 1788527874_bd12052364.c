#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int) * SIZE);
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

void releaseInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer* self, int value);
};

struct Subject {
    int value;
    Observer* observers[SIZE];
    int observerCount;
    void (*registerObserver)(Subject* self, Observer* observer);
    void (*notifyObservers)(Subject* self);
};

void subjectUpdate(Subject* self, int value) {
    self->value = value;
    self->notifyObservers(self);
}

void observerUpdate(Observer* self, int value) {
    printf("Observer updated with value: %d\n", value);
}

void subjectRegisterObserver(Subject* self, Observer* observer) {
    self->observers[self->observerCount++] = observer;
}

void subjectNotifyObservers(Subject* self) {
    for (int i = 0; i < self->observerCount; i++) {
        self->observers[i]->update(self->observers[i], self->value);
    }
}

int main() {
    Subject subject = {0};
    Observer observer = {observerUpdate};

    subject.registerObserver = subjectRegisterObserver;
    subject.notifyObservers = subjectNotifyObservers;

    subject.registerObserver(&subject, &observer);

    subjectUpdate(&subject, 42);

    releaseInstance();

    return 0;
}