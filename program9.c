#include <stdio.h>

#define BLOCK_COUNT 50

int main(void)
{
    int f[BLOCK_COUNT] = {0};
    int p, i, st, len, c, a;

    printf("Enter how many blocks already allocated: ");
    if (scanf("%d", &p) != 1 || p < 0 || p > BLOCK_COUNT) {
        printf("Invalid number of allocated blocks.\n");
        return 1;
    }

    printf("Enter blocks already allocated: ");
    for (i = 0; i < p; i++) {
        if (scanf("%d", &a) != 1 || a < 0 || a >= BLOCK_COUNT) {
            printf("Invalid block number.\n");
            return 1;
        }

        f[a] = 1;
    }

    do {
        printf("Enter index starting block and length: ");
        if (scanf("%d%d", &st, &len) != 2 ||
            st < 0 || st >= BLOCK_COUNT || len <= 0) {
            printf("Invalid starting block or length.\n");
            return 1;
        }

        if (f[st] != 0) {
            printf("%d starting block is already allocated\n", st);
        } else {
            int allocated = 0;

            for (i = st; i < BLOCK_COUNT && allocated < len; i++) {
                if (f[i] == 0) {
                    f[i] = 1;
                    allocated++;
                    printf("%d-------->%d\n", i, f[i]);
                } else {
                    printf("%d Block is already allocated\n", i);
                }
            }

            if (allocated < len) {
                printf("Only %d of %d requested blocks could be allocated.\n",
                       allocated, len);
            }
        }

        printf("Do you want to enter more file(Yes - 1/No - 0): ");
        if (scanf("%d", &c) != 1) {
            printf("Invalid choice.\n");
            return 1;
        }
    } while (c == 1);

    return 0;
}