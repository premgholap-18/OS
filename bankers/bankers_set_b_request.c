#include <stdio.h>

#define MAX 10

int n, m;
int allocation[MAX][MAX], maximum[MAX][MAX], need[MAX][MAX], available[MAX];

int safety(void)
{
    int work[MAX], done[MAX] = {0}, order[MAX], count = 0;
    for (int j = 0; j < m; j++)
        work[j] = available[j];

    while (count < n) {
        int found = 0;
        for (int i = 0; i < n; i++) {
            if (done[i])
                continue;

            int j;
            for (j = 0; j < m; j++)
                if (need[i][j] > work[j])
                    break;

            if (j == m) {
                for (j = 0; j < m; j++)
                    work[j] += allocation[i][j];
                done[i] = 1;
                order[count++] = i;
                found = 1;
            }
        }
        if (!found)
            return 0;
    }

    printf("Safe sequence:");
    for (int i = 0; i < n; i++)
        printf(" P%d", order[i]);
    puts("");
    return 1;
}

int main(void)
{
    int process, request[MAX];
    printf("Enter number of processes and resource types: ");
    if (scanf("%d%d", &n, &m) != 2 || n < 1 || n > MAX || m < 1 || m > MAX)
        return 1;

    puts("Enter Allocation matrix:");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (scanf("%d", &allocation[i][j]) != 1 || allocation[i][j] < 0)
                return 1;

    puts("Enter Max matrix:");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (scanf("%d", &maximum[i][j]) != 1 || maximum[i][j] < allocation[i][j])
                return 1;
            need[i][j] = maximum[i][j] - allocation[i][j];
        }
    }

    printf("Enter Available: ");
    for (int j = 0; j < m; j++)
        if (scanf("%d", &available[j]) != 1 || available[j] < 0)
            return 1;

    puts("Need matrix:");
    for (int i = 0; i < n; i++) {
        printf("P%d ", i);
        for (int j = 0; j < m; j++)
            printf("%d ", need[i][j]);
        puts("");
    }

    if (!safety())
        puts("Initial state is unsafe");

    printf("Enter process number (or -1 to exit): ");
    if (scanf("%d", &process) != 1 || process < -1 || process >= n)
        return 1;
    if (process == -1)
        return 0;

    printf("Enter request vector: ");
    for (int j = 0; j < m; j++)
        if (scanf("%d", &request[j]) != 1)
            return 1;

    for (int j = 0; j < m; j++) {
        if (request[j] < 0 || request[j] > need[process][j]) {
            puts("Invalid request");
            return 0;
        }
    }
    for (int j = 0; j < m; j++) {
        if (request[j] > available[j]) {
            puts("Process must wait for resources");
            return 0;
        }
    }

    for (int j = 0; j < m; j++) {
        available[j] -= request[j];
        allocation[process][j] += request[j];
        need[process][j] -= request[j];
    }

    if (safety()) {
        puts("Request granted");
    } else {
        for (int j = 0; j < m; j++) {
            available[j] += request[j];
            allocation[process][j] -= request[j];
            need[process][j] += request[j];
        }
        puts("Unsafe state. Request denied.");
    }
    return 0;
}
