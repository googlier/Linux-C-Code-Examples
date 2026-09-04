#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    char *data;
    size_t length;
} String;

void init_string(String *s) {
    s->data = malloc(MAX_LEN);
    s->length = 0;
}

void free_string(String *s) {
    free(s->data);
}

void append_string(String *s, const char *str) {
    while (s->length + strlen(str) >= MAX_LEN) {
        s->data = realloc(s->data, MAX_LEN * 2);
    }
    strcpy(s->data + s->length, str);
    s->length += strlen(str);
}

void reverse_string(String *s) {
    for (size_t i = 0; i < s->length / 2; i++) {
        char temp = s->data[i];
        s->data[i] = s->data[s->length - 1 - i];
        s->data[s->length - 1 - i] = temp;
    }
}

int main() {
    srand(time(NULL));
    String s;
    init_string(&s);

    const char *words[] = {"Hello", "world", "this", "is", "a", "test"};
    int num_words = sizeof(words) / sizeof(words[0]);

    for (int i = 0; i < num_words; i++) {
        append_string(&s, words[i]);
        append_string(&s, " ");
    }

    reverse_string(&s);
    s.data[s.length] = '\0';

    printf("Reversed string: %s\n", s.data);

    free_string(&s);

    return 0;
}