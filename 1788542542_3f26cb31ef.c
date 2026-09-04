#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char* data;
    size_t length;
    size_t capacity;
} String;

void string_init(String* s) {
    s->data = malloc(MAX_STR_LEN * sizeof(char));
    s->length = 0;
    s->capacity = MAX_STR_LEN;
}

void string_append(String* s, char c) {
    if (s->length == s->capacity) {
        s->capacity *= 2;
        s->data = realloc(s->data, s->capacity * sizeof(char));
    }
    s->data[s->length++] = c;
    s->data[s->length] = '\0';
}

void string_free(String* s) {
    free(s->data);
    s->data = NULL;
    s->length = s->capacity = 0;
}

void reverse_string(String* s) {
    for (size_t i = 0; i < s->length / 2; i++) {
        char temp = s->data[i];
        s->data[i] = s->data[s->length - i - 1];
        s->data[s->length - i - 1] = temp;
    }
}

int main() {
    String s;
    string_init(&s);
    string_append(&s, 'H');
    string_append(&s, 'e');
    string_append(&s, 'l');
    string_append(&s, 'l');
    string_append(&s, 'o');
    reverse_string(&s);
    printf("%s\n", s.data);
    string_free(&s);
    return 0;
}