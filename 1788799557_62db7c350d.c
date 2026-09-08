#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char *data;
    int size;
} String;

String* create_string(char *str) {
    String *s = (String*)malloc(sizeof(String));
    s->data = strdup(str);
    s->size = strlen(str);
    return s;
}

void destroy_string(String *s) {
    free(s->data);
    free(s);
}

char* reverse_string(String *s) {
    char *result = (char*)malloc((s->size + 1) * sizeof(char));
    for (int i = 0; i < s->size; i++) {
        result[i] = s->data[s->size - i - 1];
    }
    result[s->size] = '\0';
    return result;
}

int main() {
    String *original = create_string("Hello, World!");
    char *reversed = reverse_string(original);
    printf("Original: %s\n", original->data);
    printf("Reversed: %s\n", reversed);
    destroy_string(original);
    free(reversed);
    return 0;
}