#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    char data[MAX_LEN];
    int length;
} StringBuffer;

StringBuffer* createStringBuffer(char* initialData) {
    StringBuffer* sb = (StringBuffer*)malloc(sizeof(StringBuffer));
    sb->length = strlen(initialData);
    strcpy(sb->data, initialData);
    return sb;
}

void appendString(StringBuffer* sb, char* appendData) {
    int newLength = sb->length + strlen(appendData);
    if (newLength > MAX_LEN) {
        return;
    }
    strcat(sb->data, appendData);
    sb->length = newLength;
}

void printStringBuffer(StringBuffer* sb) {
    printf("%s\n", sb->data);
}

void destroyStringBuffer(StringBuffer* sb) {
    free(sb);
}

int main() {
    srand(time(NULL));
    char initialData[MAX_LEN];
    snprintf(initialData, MAX_LEN, "Random String: ");
    StringBuffer* sb = createStringBuffer(initialData);

    for (int i = 0; i < 5; i++) {
        char appendData[MAX_LEN];
        snprintf(appendData, MAX_LEN, "%d ", rand() % 100);
        appendString(sb, appendData);
    }

    printStringBuffer(sb);

    destroyStringBuffer(sb);

    return 0;
}