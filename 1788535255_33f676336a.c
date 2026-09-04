#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

void registerObserver(Observer *observer) {
    static Observer* observers[SIZE] = {NULL};
    static int count = 0;
    if (count < SIZE) {
        observers[count++] = observer;
    }
}

void notifyObservers(int newData) {
    for (int i = 0; i < SIZE; i++) {
        if (observers[i] != NULL) {
            observers[i]->update(newData);
        }
    }
}

void updateSingletonData(int newData) {
    Singleton* singleton = getInstance();
    singleton->data = newData;
    notifyObservers(newData);
}

// Command Design Pattern
typedef struct Command {
    void (*execute)(int);
} Command;

void executeCommand(Command *command, int data) {
    command->execute(data);
}

// Concrete Command
void concreteCommand(int data) {
    printf("Data updated to: %d\n", data);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Initial Data: %d\n", singleton->data);

    Command command = {concreteCommand};
    executeCommand(&command, singleton->data + 10);

    updateSingletonData(singleton->data + 20);

    return 0;
}