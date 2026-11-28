#include <stdio.h>

int main(void)
{
    int n, request[100], sorted[100];
    int head, initialHead, diskSize, direction;
    int i, j, temp;
    long long total = 0, currentHead;

    printf("Enter number of requests: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100)
        return 1;

    printf("Enter request sequence: ");
    for (i = 0; i < n; i++)
        if (scanf("%d", &request[i]) != 1 || request[i] < 0)
            return 1;

    printf("Enter initial head position: ");
    if (scanf("%d", &head) != 1 || head < 0)
        return 1;

    initialHead = head;

    printf("Enter disk size (number of cylinders): ");
    if (scanf("%d", &diskSize) != 1 || diskSize <= head)
        return 1;

    for (i = 0; i < n; i++)
        if (request[i] >= diskSize)
            return 1;

    printf("Enter direction (1 for Right, 0 for Left): ");
    if (scanf("%d", &direction) != 1)
        return 1;

    // Copy requests into another array
    for (i = 0; i < n; i++)
        sorted[i] = request[i];

    // Sort requests in ascending order
    for (i = 0; i < n - 1; i++)
    {

        for (j = 0; j < n - i - 1; j++)
        {
            if (sorted[j] > sorted[j + 1])
            {
                temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    currentHead = head;

    printf("\nC-SCAN Service Order: ");

    if (direction == 1) // Move Right first
    {
        // Service requests at or above the initial head
        for (i = 0; i < n; i++)
        {
            if (sorted[i] >= initialHead)
            {
                printf("%d ", sorted[i]);
                total += sorted[i] - currentHead;
                currentHead = sorted[i];
            }

        }

        // Move to the last cylinder
        total += (diskSize - 1) - currentHead;
        currentHead = diskSize - 1;

        // C-SCAN returns to cylinder 0 without servicing on the way
        total += diskSize - 1;
        currentHead = 0;

        // Continue servicing lower requests in ascending order
        for (i = 0; i < n; i++)
        {
            if (sorted[i] < initialHead)
            {
                printf("%d ", sorted[i]);
                total += sorted[i] - currentHead;
                currentHead = sorted[i];
            }
        }
    }
    else if (direction == 0) // Move Left first
    {
        // Service requests at or below the initial head
        for (i = n - 1; i >= 0; i--)
        {

            if (sorted[i] <= initialHead)
            {
                printf("%d ", sorted[i]);
                total += currentHead - sorted[i];
                currentHead = sorted[i];
            }
        }

        // Move to cylinder 0
        total += currentHead;
        currentHead = 0;

        // C-SCAN returns to the last cylinder without servicing
        total += diskSize - 1;
        currentHead = diskSize - 1;

        // Continue servicing higher requests in descending order
        for (i = n - 1; i >= 0; i--)
        {
            if (sorted[i] > initialHead)
            {
                printf("%d ", sorted[i]);
                total += currentHead - sorted[i];
                currentHead = sorted[i];
            }
        }

    }
    else
    {
        printf("\nInvalid direction!");
        return 1;
    }

    printf("\nTotal head movement = %lld cylinders\n", total);

    return 0;
}
