/* Optimal: read input, apply the algorithm, and print the result. */

#include <stdio.h>

#define LENGTH 16

int main(void)
{
    const int pages[LENGTH] = {12, 15, 12, 18, 6, 8, 11, 12, 19, 12, 6, 8, 12, 15, 19, 8};
    int frames[LENGTH], n, faults = 0;

    printf("Enter number of frames: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > LENGTH)
        return 1;

    for (int j = 0; j < n; j++)
        frames[j] = -1;

    printf("Page  Frames  Result\n");
    for (int i = 0; i < LENGTH; i++) {
        int slot = -1;
        for (int j = 0; j < n; j++)
            if (frames[j] == pages[i])
                slot = j;

        int fault = slot == -1;
        if (fault) {
            faults++;
            slot = 0;
            int farthest = -1;
            for (int j = 0; j < n; j++) {
                if (frames[j] == -1) {
                    slot = j;
                    break;
                }

                int next = i + 1;
                while (next < LENGTH && pages[next] != frames[j])
                    next++;

                if (next > farthest) {
                    farthest = next;
                    slot = j;
                }
            }
            frames[slot] = pages[i];

        }

        printf("%4d  ", pages[i]);
        for (int j = 0; j < n; j++) {
            if (frames[j] == -1)
                printf("- ");
            else
                printf("%d ", frames[j]);
        }
        printf("%s\n", fault ? "Fault" : "Hit");
    }

    printf("Total page faults = %d\n", faults);
    return 0;
}
