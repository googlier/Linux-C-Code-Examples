#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char *data;
    int length;
} String;

String* create_string(const char *str) {
    String *s = malloc(sizeof(String));
    s->length = strlen(str);
    s->data = malloc((s->length + 1) * sizeof(char));
    strcpy(s->data, str);
    return s;
}

void destroy_string(String *s) {
    free(s->data);
    free(s);
}

void reverse_string(String *s) {
    for (int i = 0; i < s->length / 2; i++) {
        char temp = s->data[i];
        s->data[i] = s->data[s->length - i - 1];
        s->data[s->length - i - 1] = temp;
    }
}

int main() {
    String *s = create_string("Hello, World!");
    reverse_string(s);
    printf("%s\n", s->data);
    destroy_string(s);
    return 0;
}