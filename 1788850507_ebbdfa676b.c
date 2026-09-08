#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    char data[MAX_LENGTH];
    int length;
} String;

void initString(String *str, const char *initData) {
    strcpy(str->data, initData);
    str->length = strlen(initData);
}

void appendString(String *str, const char *appendData) {
    str->length += strlen(appendData);
    strcat(str->data, appendData);
}

void printString(const String *str) {
    printf("%s\n", str->data);
}

int main() {
    srand(time(NULL));

    String sentence;
    initString(&sentence, "Hello, ");

    String name[5] = {"Alice", "Bob", "Charlie", "David", "Eve"};
    int index = rand() % 5;
    appendString(&sentence, name[index]);
    appendString(&sentence, "! Today is ");

    char day[10];
    sprintf(day, "%d", rand() % 31 + 1);
    appendString(&sentence, day);
    appendString(&sentence, "th of ");

    char month[10];
    sprintf(month, "%d", rand() % 12 + 1);
    appendString(&sentence, month);
    appendString(&sentence, "th, ");

    char year[5];
    sprintf(year, "%d", rand() % 100 + 2023);
    appendString(&sentence, year);
    appendString(&sentence, ".");

    printString(&sentence);

    return 0;
}