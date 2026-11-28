/* Bankers set b request: read input, apply the algorithm, and print the result. */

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

void request_resources(void)
{
    int process, request[MAX];
    printf("Enter process number: ");
    if (scanf("%d", &process) != 1 || process < 0 || process >= n)
        return;

    printf("Enter request vector: ");
    for (int j = 0; j < m; j++)
        if (scanf("%d", &request[j]) != 1)
            return;

    for (int j = 0; j < m; j++) {
        if (request[j] < 0 || request[j] > need[process][j]) {
            puts("Invalid request");
            return;
        }
    }
    for (int j = 0; j < m; j++) {
        if (request[j] > available[j]) {
            puts("Process must wait for resources");
            return;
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
}

int read_matrix(int matrix[MAX][MAX])
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (scanf("%d", &matrix[i][j]) != 1 || matrix[i][j] < 0)
                return 0;
    return 1;
}

int find_need(void)
{
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (maximum[i][j] < allocation[i][j]) {
                puts("Max must be at least Allocation.");
                return 0;
            }
            need[i][j] = maximum[i][j] - allocation[i][j];
        }
    }
    return 1;
}

void display_matrices(void)
{
    puts("Process  Allocation  Max  Need");
    for (int i = 0; i < n; i++) {
        printf("P%d       ", i);
        for (int j = 0; j < m; j++)
            printf("%d ", allocation[i][j]);
        printf("    ");
        for (int j = 0; j < m; j++)
            printf("%d ", maximum[i][j]);
        printf("    ");
        for (int j = 0; j < m; j++)
            printf("%d ", need[i][j]);
        puts("");
    }

    printf("Available:");
    for (int j = 0; j < m; j++)
        printf(" %d", available[j]);
    puts("");
}

int main(void)
{
    int choice, have_allocation = 0, have_max = 0, have_available = 0;

    printf("Enter number of processes and resource types: ");
    if (scanf("%d%d", &n, &m) != 2 || n < 1 || n > MAX || m < 1 || m > MAX)
        return 1;

    do {
        puts("\n1. Accept Allocation");
        puts("2. Accept Max");
        puts("3. Calculate Need");
        puts("4. Accept Available");
        puts("5. Display Matrices");
        puts("6. Accept Request and Apply Banker's Algorithm");
        puts("7. Exit");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1)
            return 1;

        switch (choice) {
        case 1:
            puts("Enter Allocation matrix:");
            if (!read_matrix(allocation))
                return 1;
            have_allocation = 1;
            break;
        case 2:
            puts("Enter Max matrix:");
            if (!read_matrix(maximum))
                return 1;
            have_max = 1;
            break;
        case 4:
            printf("Enter Available: ");
            for (int j = 0; j < m; j++)
                if (scanf("%d", &available[j]) != 1 || available[j] < 0)
                    return 1;
            have_available = 1;
            break;
        case 3:
        case 5:
        case 6:
            if (!have_allocation || !have_max || (choice != 3 && !have_available)) {
                puts("Enter the required data first.");
                break;
            }
            if (!find_need())
                break;
            if (choice == 3)
                puts("Need calculated.");
            else if (choice == 5)
                display_matrices();
            else
                request_resources();
            break;
        case 7:
            break;
        default:
            puts("Invalid choice.");
        }
    } while (choice != 7);

    return 0;
}
