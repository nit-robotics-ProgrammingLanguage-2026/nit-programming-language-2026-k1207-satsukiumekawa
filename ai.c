#include <stdio.h>
#include <string.h>

#define SIZE 10
#define EMPTY -1
#define DELETED -2

int main(void)
{
    int table[SIZE];

    for (int i = 0; i < SIZE; i++) {
        table[i] = EMPTY;
    }

    int q;
    if (scanf("%d", &q) != 1) return 0;

    for (int i = 0; i < q; i++) {
        char command[20];
        int key;

        if (scanf("%19s %d", command, &key) != 2) return 0;

        int h = key % SIZE;

        if (strcmp(command, "insert") == 0) {
            int deleted_pos = -1;
            int empty_pos = -1;
            int found = 0;

            for (int step = 0; step < SIZE; step++) {
                int pos = (h + step) % SIZE;

                if (table[pos] == key) {
                    found = 1;
                    break;
                }

                if (table[pos] == DELETED && deleted_pos == -1) {
                    deleted_pos = pos;
                }

                if (table[pos] == EMPTY) {
                    empty_pos = pos;
                    break;
                }
            }

            if (!found) {
                if (deleted_pos != -1) {
                    table[deleted_pos] = key;
                } else if (empty_pos != -1) {
                    table[empty_pos] = key;
                }
            }
        }
        else if (strcmp(command, "delete") == 0) {
            for (int step = 0; step < SIZE; step++) {
                int pos = (h + step) % SIZE;

                if (table[pos] == EMPTY) {
                    break;
                }

                if (table[pos] == key) {
                    table[pos] = DELETED;
                    break;
                }
            }
        }
        else if (strcmp(command, "find") == 0) {
            int idx = -1;
            int probes = 0;

            for (int step = 0; step < SIZE; step++) {
                int pos = (h + step) % SIZE;
                probes++;

                if (table[pos] == key) {
                    idx = pos;
                    break;
                }

                if (table[pos] == EMPTY) {
                    break;
                }
            }

            printf("idx=%d probes=%d\n", idx, probes);
        }
    }

    return 0;
}
