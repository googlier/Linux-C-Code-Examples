#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    char *data;
    int length;
} String;

void init_string(String *str) {
    str->data = NULL;
    str->length = 0;
}

void destroy_string(String *str) {
    free(str->data);
    str->data = NULL;
    str->length = 0;
}

void append_string(String *str, char *new_data) {
    int new_length = strlen(new_data);
    char *new_str = realloc(str->data, str->length + new_length + 1);
    if (new_str == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }
    str->data = new_str;
    strcpy(str->data + str->length, new_data);
    str->length += new_length;
}

void reverse_string(String *str) {
    for (int i = 0; i < str->length / 2; i++) {
        char temp = str->data[i];
        str->data[i] = str->data[str->length - i - 1];
        str->data[str->length - i - 1] = temp;
    }
}

void shuffle_string(String *str) {
    srand(time(NULL));
    for (int i = str->length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = str->data[i];
        str->data[i] = str->data[j];
        str->data[j] = temp;
    }
}

int main() {
    String str;
    init_string(&str);

    append_string(&str, "Hello");
    append_string(&str, " ");
    append_string(&str, "World");

    printf("Original String: %s\n", str.data);

    reverse_string(&str);
    printf("Reversed String: %s\n", str.data);

    shuffle_string(&str);
    printf("Shuffled String: %s\n", str.data);

    destroy_string(&str);

    return 0;
}