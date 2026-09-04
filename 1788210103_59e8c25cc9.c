#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    char *data;
    size_t length;
} String;

String create_string(const char *initial_data) {
    String s;
    s.data = strdup(initial_data);
    s.length = strlen(initial_data);
    return s;
}

void destroy_string(String *s) {
    free(s->data);
    s->data = NULL;
    s->length = 0;
}

void append_string(String *s, const char *to_append) {
    s->data = realloc(s->data, s->length + strlen(to_append) + 1);
    strcat(s->data, to_append);
    s->length += strlen(to_append);
}

void reverse_string(String *s) {
    char temp;
    for (size_t i = 0; i < s->length / 2; i++) {
        temp = s->data[i];
        s->data[i] = s->data[s->length - i - 1];
        s->data[s->length - i - 1] = temp;
    }
}

int main() {
    srand(time(NULL));
    String str = create_string("Hello");
    append_string(&str, ", World!");
    reverse_string(&str);
    printf("%s\n", str.data);
    destroy_string(&str);
    return 0;
}