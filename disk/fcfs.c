#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int request[100], n, head;
    long long total = 0, i;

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

    // Service requests in the order entered
    for (i = 0; i < n; i++)
    {
        printf("%d ", request[i]);

        // Add movement from current head to request
        total += abs(head - request[i]);

        // Update head position
        head = request[i];
    }

    printf("\nTotal head movement = %lld\n", total);

    return 0;
}
