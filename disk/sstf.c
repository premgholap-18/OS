#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int request[100], visited[100] = {0};
    int n, head;
    long long total = 0;
    int i, j, distance, min, pos;

    // Accept input from the user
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

    printf("Service order: ");

    // Find and service the nearest unvisited request
    for (i = 0; i < n; i++)
    {
        min = 0;
        pos = -1;

        for (j = 0; j < n; j++)
        {
            if (visited[j] == 0)
            {
                distance = abs(head - request[j]);

                if (pos == -1 || distance < min ||
                    (distance == min && request[j] > request[pos]))
                {
                    min = distance;
                    pos = j;
                }
            }
        }

        printf("%d ", request[pos]);
        total += min;
        head = request[pos];
        visited[pos] = 1;
    }

    printf("\nTotal head movement = %lld\n", total);

    return 0;
}
