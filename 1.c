#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char direction;
    int turns;
} instr;

int main(int argc, char *argv[])
{
    FILE* fd;
    char buffer[10];
    fd = fopen(argv[1], "r");
    if (fd == NULL) return 1;
    int no_lines = 0;
    while (fscanf(fd, "%s\n", buffer) == 1) {
        no_lines++;
    }
    rewind(fd);
    int i = 0;
    instr block;
    instr blocks[no_lines];
    while (fscanf(fd, "%s\n", buffer) == 1) {
        // printf("%d (%lu): %s\n", i, sizeof(buffer), buffer);
        sscanf(buffer, "%c%d", &block.direction, &block.turns);
        // printf("%c%d\n", block.direction, block.turns);
        blocks[i] = block;
        i++;
    }
    fclose(fd);
    // for (int k = 0; k < no_lines; k++) {
    //     printf("%c%d\n", blocks[k].direction, blocks[k].turns);
    // }
    printf("Total lines read: %d\n", no_lines);
    int current = 50;
    int password = 0;
    for (int k = 0; k < no_lines; k++) {
        switch (blocks[k].direction) {
            case 'L':
                current = current - (blocks[k].turns%100);
                break;
            case 'R':
                current = current + (blocks[k].turns%100);
        }
        if (current < 0) {
            while (current < 0) {
                current += 100;
            }
        } else if (current > 99) {
            while (current > 99) {
                current -= 100;
            }
        }
        printf("%c%d -> %d\n", blocks[k].direction, blocks[k].turns, current);
        if (current == 0) password++;
    }
    printf("Password should be: %d\n", password);
    return 0;
}
