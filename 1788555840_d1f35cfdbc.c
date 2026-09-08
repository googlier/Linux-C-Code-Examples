#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
struct Logger {
    char* log;
    struct Logger* instance;
};

struct Logger* Logger_getInstance() {
    static struct Logger instance;
    if (instance.instance == NULL) {
        instance.log = (char*)malloc(100 * sizeof(char));
        instance.log[0] = '\0';
        instance.instance = &instance;
    }
    return instance.instance;
}

void Logger_log(const char* message) {
    struct Logger* logger = Logger_getInstance();
    strcat(logger->log, message);
    strcat(logger->log, "\n");
}

void Logger_printLog() {
    struct Logger* logger = Logger_getInstance();
    printf("Log:\n%s", logger->log);
}

void* threadFunc(void* arg) {
    int* id = (int*)arg;
    for (int i = 0; i < 5; i++) {
        Logger_log("Thread ");
        Logger_log(id);
        Logger_log(" logging message ");
        Logger_log(id);
        Logger_log(" ");
        Logger_log(id);
        sleep(1);
    }
    free(id);
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t threads[10];
    for (int i = 0; i < 10; i++) {
        int* id = (int*)malloc(sizeof(int));
        *id = i;
        pthread_create(&threads[i], NULL, threadFunc, id);
    }
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }
    Logger_printLog();
    return 0;
}