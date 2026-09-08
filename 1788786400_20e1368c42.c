#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        srand(time(0));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int*);
};

struct Subject {
    int* data;
    Observer* observers[ARRAY_SIZE];
    int observerCount;
    void (*attach)(Subject*, Observer*);
    void (*notify)(Subject*);
};

void attach(Subject* subject, Observer* observer) {
    subject->observers[subject->observerCount++] = observer;
}

void notify(Subject* subject) {
    for (int i = 0; i < subject->observerCount; i++) {
        subject->observers[i]->update(subject->observers[i], subject->data);
    }
}

void update(Observer* observer, int* data) {
    printf("Observer received data: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
}

int main() {
    Subject subject;
    subject.data = getInstance();
    subject.observerCount = 0;

    Observer observer;
    observer.update = update;

    attach(&subject, &observer);

    subject.data[0] = 42;
    notify(&subject);

    freeInstance();

    return 0;
}