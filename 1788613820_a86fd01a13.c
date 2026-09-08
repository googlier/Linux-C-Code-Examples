#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

typedef struct {
    char *data;
    size_t length;
} String;

void initString(String *str, const char *initData) {
    str->data = strdup(initData);
    str->length = strlen(initData);
}

void freeString(String *str) {
    free(str->data);
    str->data = NULL;
    str->length = 0;
}

void appendString(String *str, const char *appendData) {
    size_t newLength = str->length + strlen(appendData);
    char *newData = realloc(str->data, newLength + 1);
    strcpy(newData + str->length, appendData);
    str->data = newData;
    str->length = newLength;
}

typedef struct {
    String message;
} Log;

void logMessage(Log *log, const char *message) {
    initString(&log->message, message);
}

void freeLog(Log *log) {
    freeString(&log->message);
}

int main() {
    srand(time(NULL));
    String logMessage;
    Log log;

    initString(&logMessage, "Log entry: ");
    logMessage.log = &log;

    appendString(&logMessage, "Error ");
    appendString(&logMessage, "occurred ");

    log.logMessage(&log, logMessage.data);

    freeString(&logMessage);
    freeLog(&log);

    return 0;
}