#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton pattern to ensure only one instance of the logger
typedef struct Logger {
    FILE *file;
} Logger;

Logger* Logger_getInstance() {
    static Logger instance;
    if (!instance.file) {
        instance.file = fopen("log.txt", "w");
        if (!instance.file) {
            fprintf(stderr, "Failed to open log file\n");
            exit(1);
        }
    }
    return &instance;
}

void Logger_log(const char *message) {
    Logger *logger = Logger_getInstance();
    fprintf(logger->file, "%s\n", message);
}

// Observer pattern to manage subscribers
typedef struct Observer {
    void (*update)(const char *);
    struct Observer *next;
} Observer;

void Observer_notify(const char *message) {
    Observer *observer = observer_list;
    while (observer) {
        observer->update(message);
        observer = observer->next;
    }
}

Observer *observer_list = NULL;

void Observer_subscribe(void (*update)(const char *)) {
    Observer *new_observer = (Observer *)malloc(sizeof(Observer));
    new_observer->update = update;
    new_observer->next = observer_list;
    observer_list = new_observer;
}

// Strategy pattern to manage different logging strategies
typedef struct LoggingStrategy {
    void (*log)(const char *);
} LoggingStrategy;

void Strategy_logToFile(const char *message) {
    Logger_log(message);
}

void Strategy_logToConsole(const char *message) {
    printf("%s\n", message);
}

LoggingStrategy logging_strategy = { Strategy_logToFile };

void LoggingStrategy_setStrategy(void (*log)(const char *)) {
    logging_strategy.log = log;
}

void LoggingStrategy_log(const char *message) {
    logging_strategy.log(message);
}

int main() {
    srand(time(NULL));

    Observer_subscribe(Strategy_logToFile);
    Observer_subscribe(Strategy_logToConsole);

    for (int i = 0; i < MAX_SIZE; i++) {
        int random_number = rand() % 100;
        char buffer[20];
        sprintf(buffer, "Random number %d", random_number);
        LoggingStrategy_log(buffer);
    }

    Observer *observer = observer_list;
    while (observer) {
        Observer *next = observer->next;
        free(observer);
        observer = next;
    }

    fclose(Logger_getInstance()->file);

    return 0;
}