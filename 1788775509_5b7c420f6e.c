#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    char data[MAX_LEN];
} String;

typedef struct {
    void (*concatenate)(String*, String*);
} Strategy;

void concatenate_concatenate(String* s1, String* s2) {
    strcat(s1->data, s2->data);
}

Strategy strategies[] = {
    {concatenate_concatenate}
};

int main() {
    srand(time(NULL));
    int num_strings = rand() % 5 + 2;
    String* strings = (String*)malloc(num_strings * sizeof(String));
    for (int i = 0; i < num_strings; i++) {
        int len = rand() % MAX_LEN;
        for (int j = 0; j < len; j++) {
            strings[i].data[j] = 'a' + rand() % 26;
        }
        strings[i].data[len] = '\0';
    }

    Strategy* strategy = &strategies[rand() % 1];

    for (int i = 1; i < num_strings; i++) {
        strategy->concatenate(&strings[0], &strings[i]);
    }

    printf("Result: %s\n", strings[0].data);

    free(strings);
    return 0;
}