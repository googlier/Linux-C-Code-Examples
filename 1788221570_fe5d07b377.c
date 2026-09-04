#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

typedef struct {
    char data[MAX_STR_LEN];
} String;

typedef struct {
    void (*display)(String*);
} DisplayStrategy;

void consoleDisplay(String* s) {
    printf("%s\n", s->data);
}

DisplayStrategy displayStrategy = {
    .display = consoleDisplay
};

String* createString(const char* str) {
    String* s = (String*)malloc(sizeof(String));
    strncpy(s->data, str, MAX_STR_LEN);
    return s;
}

void freeString(String* s) {
    free(s);
}

void executeStrategy(DisplayStrategy* strategy, String* s) {
    strategy->display(s);
}

int main() {
    srand(time(NULL));

    char str[MAX_STR_LEN];
    snprintf(str, MAX_STR_LEN, "Random string: %d", rand() % 1000);

    String* myString = createString(str);
    executeStrategy(&displayStrategy, myString);

    freeString(myString);

    return 0;
}