#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

// Singleton design pattern
typedef struct {
    int *data;
    int count;
} Singleton;

Singleton *getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int *)malloc(ARRAY_SIZE * sizeof(int));
        instance.count = 0;
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 10000;
        }
    }
    return &instance;
}

// Factory design pattern
typedef struct {
    Singleton *singleton;
} Factory;

Factory createFactory() {
    Factory factory;
    factory.singleton = getInstance();
    return factory;
}

// Observer design pattern
typedef struct {
    int value;
    void (*update)(void *, int);
} Observer;

void updateObserver(void *observer, int value) {
    Observer *obs = (Observer *)observer;
    obs->value = value;
    obs->update(obs, value);
}

// Command design pattern
typedef struct {
    void (*execute)(void *);
} Command;

void executeCommand(void *command) {
    Command *cmd = (Command *)command;
    cmd->execute(cmd);
}

// Mediator design pattern
typedef struct {
    void (*sendMessage)(void *, void *, int);
} Mediator;

void sendMessage(Mediator *mediator, void *sender, int message) {
    mediator->sendMessage(mediator, sender, message);
}

int main() {
    srand(time(0));

    Factory factory = createFactory();
    Singleton *singleton = factory.singleton;

    Observer observer;
    observer.value = 0;
    observer.update = updateObserver;

    Command command;
    command.execute = executeCommand;

    Mediator mediator;
    mediator.sendMessage = sendMessage;

    // Simulate some operations
    int randomIndex = rand() % ARRAY_SIZE;
    int randomValue = singleton->data[randomIndex];
    observer.update(&observer, randomValue);
    command.execute(&command);
    mediator.sendMessage(&mediator, &observer, randomValue);

    return 0;
}