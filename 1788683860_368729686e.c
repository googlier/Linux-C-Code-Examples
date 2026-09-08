#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    int length;
    char **array;
} StringList;

StringList* createStringList(int length) {
    StringList *list = (StringList*)malloc(sizeof(StringList));
    list->length = length;
    list->array = (char**)malloc(length * sizeof(char*));
    for (int i = 0; i < length; i++) {
        list->array[i] = (char*)malloc(MAX_LEN * sizeof(char));
    }
    return list;
}

void freeStringList(StringList *list) {
    for (int i = 0; i < list->length; i++) {
        free(list->array[i]);
    }
    free(list->array);
    free(list);
}

void shuffleStringList(StringList *list) {
    srand(time(NULL));
    for (int i = list->length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char *temp = list->array[i];
        list->array[i] = list->array[j];
        list->array[j] = temp;
    }
}

void printStringList(StringList *list) {
    for (int i = 0; i < list->length; i++) {
        printf("%s\n", list->array[i]);
    }
}

int main() {
    int length = 5;
    StringList *list = createStringList(length);
    for (int i = 0; i < length; i++) {
        snprintf(list->array[i], MAX_LEN, "String %d", i + 1);
    }

    printf("Original list:\n");
    printStringList(list);

    shuffleStringList(list);

    printf("\nShuffled list:\n");
    printStringList(list);

    freeStringList(list);

    return 0;
}