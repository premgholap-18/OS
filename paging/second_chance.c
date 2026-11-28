/* Second chance: read input, apply the algorithm, and print the result. */

#include <stdio.h>

#define LENGTH 16

int main(void)
{
    const int pages[LENGTH] = {2, 5, 2, 8, 5, 4, 1, 2, 3, 2, 6, 1, 2, 5, 9, 8};
    int frames[LENGTH], n, faults = 0;
    int hand = 0, used[LENGTH] = {0};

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
            while (used[hand]) {
                used[hand] = 0;
                hand = (hand + 1) % n;
            }
            slot = hand;
            hand = (hand + 1) % n;
            frames[slot] = pages[i];

            used[slot] = 0;
        } else {
            used[slot] = 1;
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
