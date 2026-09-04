#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    char *data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (char*)malloc(100 * sizeof(char));
        strcpy(instance->data, "Singleton Instance");
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(char*);
} Observer;

typedef struct Subject {
    Observer** observers;
    int count;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    subject->observers = (Observer**)realloc(subject->observers, (subject->count + 1) * sizeof(Observer*));
    subject->observers[subject->count++] = observer;
}

void notifyObservers(Subject* subject, char* message) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(message);
    }
}

void updateMessage(Observer* observer, char* message) {
    printf("Message received: %s\n", message);
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;
    char random_string[20];
    sprintf(random_string, "Random Number: %d", random_number);

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %s\n", singletonInstance->data);

    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->observers = NULL;
    subject->count = 0;

    Observer observer = {updateMessage};
    addObserver(subject, &observer);

    notifyObservers(subject, random_string);

    return 0;
}