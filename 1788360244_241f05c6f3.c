#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

static Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->value = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct {
    void (*update)(int);
} Observer;

Observer* createObserver(void (*update)(int)) {
    Observer* obs = (Observer*)malloc(sizeof(Observer));
    if (obs == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    obs->update = update;
    return obs;
}

void registerObserver(Observer* obs) {
    // Registration logic here
    printf("Observer registered\n");
}

void notifyObservers(int value) {
    // Notification logic here
    printf("Notifying observers with value: %d\n", value);
}

// Subject
typedef struct {
    int value;
    Observer* observers[MAX_INSTANCE];
    int observerCount;
} Subject;

void attach(Subject* subj, Observer* obs) {
    subj->observers[subj->observerCount++] = obs;
    printf("Attached observer\n");
}

void setSubjectValue(Subject* subj, int value) {
    subj->value = value;
    notifyObservers(subj->value);
}

int main() {
    srand(time(NULL));

    Subject subj;
    subj.observerCount = 0;

    Observer* obs = createObserver((void (*)(int))printf);
    attach(&subj, obs);

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    setSubjectValue(&subj, 42);

    return 0;
}