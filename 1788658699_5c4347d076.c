#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClass(name) \
typedef struct name##Singleton { \
    void (*init)(struct name##Singleton*); \
    void (*log)(struct name##Singleton*, const char*); \
    struct name##Singleton* instance; \
} name##Singleton; \
name##Singleton* name##SingletonGetInstance() { \
    static name##Singleton instance = { \
        .init = NULL, \
        .log = NULL, \
        .instance = NULL \
    }; \
    if (instance.instance == NULL) { \
        instance.instance = (name##Singleton*)malloc(sizeof(name##Singleton)); \
        instance.init(instance.instance); \
    } \
    return instance.instance; \
} \
void name##SingletonSetInit(name##Singleton* self, void (*init)(name##Singleton*)) { \
    self->init = init; \
} \
void name##SingletonSetLog(name##Singleton* self, void (*log)(name##Singleton*, const char*)) { \
    self->log = log; \
} \
void name##SingletonLog(name##Singleton* self, const char* message) { \
    self->log(self, message); \
} \
void name##SingletonInit(name##Singleton* self) { \
    self->log = name##SingletonLog; \
    printf("Singleton initialized\n"); \
}

// Singleton Usage
SingletonClass(Logger)

void main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;

    Logger* logger = LoggerGetInstance();
    LoggerSetInit(logger, LoggerInit);
    LoggerSetLog(logger, LoggerLog);

    LoggerLog(logger, "Random number generated: ");
    printf("%d\n", randomNumber);
}