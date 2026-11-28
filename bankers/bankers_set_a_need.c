/* Bankers set a need: read input, apply the algorithm, and print the result. */

#include <stdio.h>

int main(void)
{
    int alloc[5][3] = {{0,1,0}, {2,0,0}, {3,0,2}, {2,1,1}, {0,0,2}};
    int max[5][3] = {{7,5,3}, {3,2,2}, {9,0,2}, {2,2,2}, {4,3,3}};
    int need[5][3], available[3];

    printf("Enter Available for A, B and C: ");
    for (int j = 0; j < 3; j++)
        if (scanf("%d", &available[j]) != 1 || available[j] < 0)
            return 1;

    printf("Process  Allocation  Max     Need\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 3; j++)
            need[i][j] = max[i][j] - alloc[i][j];

        printf("P%d       %d %d %d      %d %d %d   %d %d %d\n", i,
               alloc[i][0], alloc[i][1], alloc[i][2],
               max[i][0], max[i][1], max[i][2],
               need[i][0], need[i][1], need[i][2]);
    }
    printf("Available = %d %d %d\n", available[0], available[1], available[2]);
    return 0;
}
