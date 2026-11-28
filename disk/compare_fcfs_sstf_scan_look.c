#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n, request[100], sorted[100], visited[100];
    int head, initialHead, diskSize, direction;
    int i, j, temp, currentHead, index;
    long long total[4] = {0, 0, 0, 0};
    int distance, minimum, best;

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

    if (direction != 0 && direction != 1)
    {
        printf("Invalid direction!");
        return 1;
    }

    // Sort requests for SCAN and LOOK
    for (i = 0; i < n; i++)
        sorted[i] = request[i];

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

    // 1. FCFS: Service requests in the given order
    currentHead = head;

    printf("\nFCFS Service Order: ");
    for (i = 0; i < n; i++)
    {
        printf("%d ", request[i]);
        total[0] += abs(request[i] - currentHead);
        currentHead = request[i];
    }

    printf("\nFCFS Total Head Movement = %lld\n", total[0]);

    // 2. SSTF: Select the nearest unvisited request
    for (i = 0; i < n; i++)
        visited[i] = 0;

    currentHead = head;

    printf("\nSSTF Service Order: ");

    for (i = 0; i < n; i++)
    {
        minimum = 0;
        index = -1;

        // Find the unvisited request nearest to the head
        for (j = 0; j < n; j++)
        {
            if (visited[j] == 0)
            {
                distance = abs(request[j] - currentHead);

                if (index == -1 || distance < minimum ||
                    (distance == minimum && request[j] > request[index]))
                {
                    minimum = distance;
                    index = j;
                }
            }
        }

        // Service the nearest request
        visited[index] = 1;
        printf("%d ", request[index]);

        total[1] += abs(request[index] - currentHead);

        currentHead = request[index];
    }

    printf("\nSSTF Total Head Movement = %lld\n", total[1]);

    // 3. SCAN: Move to the disk end, then reverse direction
    currentHead = head;

    printf("\nSCAN Service Order: ");

    if (direction == 1) // Right first
    {
        // Service requests on the right side
        for (i = 0; i < n; i++)
        {
            if (sorted[i] >= initialHead)
            {
                printf("%d ", sorted[i]);
                total[2] += sorted[i] - currentHead;
                currentHead = sorted[i];
            }
        }

        // Move to the last cylinder
        total[2] += (diskSize - 1) - currentHead;
        currentHead = diskSize - 1;

        // Reverse and service requests on the left
        for (i = n - 1; i >= 0; i--)
        {
            if (sorted[i] < initialHead)
            {
                printf("%d ", sorted[i]);
                total[2] += currentHead - sorted[i];
                currentHead = sorted[i];
            }
        }
    }
    else // Left first
    {
        // Service requests on the left side
        for (i = n - 1; i >= 0; i--)
        {
            if (sorted[i] <= initialHead)
            {
                printf("%d ", sorted[i]);
                total[2] += currentHead - sorted[i];
                currentHead = sorted[i];
            }
        }

        // Move to cylinder 0

        total[2] += currentHead;
        currentHead = 0;

        // Reverse and service requests on the right
        for (i = 0; i < n; i++)
        {
            if (sorted[i] > initialHead)
            {
                printf("%d ", sorted[i]);
                total[2] += sorted[i] - currentHead;
                currentHead = sorted[i];
            }
        }
    }

    printf("\nSCAN Total Head Movement = %lld\n", total[2]);

    // 4. LOOK: Reverse at the last request, not at the disk end
    currentHead = head;

    printf("\nLOOK Service Order: ");

    if (direction == 1) // Right first
    {
        // Service requests on the right in ascending order
        for (i = 0; i < n; i++)

        {
            if (sorted[i] >= initialHead)
            {
                printf("%d ", sorted[i]);
                total[3] += abs(sorted[i] - currentHead);
                currentHead = sorted[i];
            }
        }

        // Reverse at the last request and service the left side
        for (i = n - 1; i >= 0; i--)
        {
            if (sorted[i] < initialHead)
            {
                printf("%d ", sorted[i]);
                total[3] += abs(sorted[i] - currentHead);
                currentHead = sorted[i];
            }
        }
    }
    else // Left first
    {
        // Service requests on the left in descending order
        for (i = n - 1; i >= 0; i--)
        {
            if (sorted[i] <= initialHead)

            {
                printf("%d ", sorted[i]);
                total[3] += abs(sorted[i] - currentHead);
                currentHead = sorted[i];
            }
        }

        // Reverse at the last request and service the right side
        for (i = 0; i < n; i++)
        {
            if (sorted[i] > initialHead)
            {
                printf("%d ", sorted[i]);
                total[3] += abs(sorted[i] - currentHead);
                currentHead = sorted[i];
            }
        }
    }

    printf("\nLOOK Total Head Movement = %lld\n", total[3]);

    // Display average head movement for each algorithm
    printf("\n--- Comparative Report ---\n");

    printf("FCFS Average Head Movement = %.2f\n",
    (float)total[0] / n);

    printf("SSTF Average Head Movement = %.2f\n",
    (float)total[1] / n);

    printf("SCAN Average Head Movement = %.2f\n",
    (float)total[2] / n);

    printf("LOOK Average Head Movement = %.2f\n",
    (float)total[3] / n);

    // Find the algorithm with the least total movement
    best = 0;

    for (i = 1; i < 4; i++)
    {
        if (total[i] < total[best])
            best = i;
    }

    printf("\nBest Algorithm: ");

    if (best == 0)
        printf("FCFS\n");
    else if (best == 1)
        printf("SSTF\n");
    else if (best == 2)

        printf("SCAN\n");
    else
        printf("LOOK\n");

    return 0;
}
