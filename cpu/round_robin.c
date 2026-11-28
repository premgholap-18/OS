#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    int n, clock = 0, completed = 0;
    int pid[20], at[20], bt1[20], bt2[20], bt[20];
    int ct[20], wt[20], tat[20];
    int quantum;
    int remaining[20];
    int queue[20], front = 0, rear = 0, added[20] = {0};
    float wtavg = 0, tatavg = 0;

    srand((unsigned)time(NULL));
    printf("Enter number of processes: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 20)
        return 1;
    printf("Enter time quantum: ");
    if (scanf("%d", &quantum) != 1 || quantum < 1)
        return 1;

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Enter arrival time and first burst for P%d: ", pid[i]);
        if (scanf("%d%d", &at[i], &bt1[i]) != 2 || at[i] < 0 || bt1[i] < 1)
            return 1;

        bt2[i] = rand() % 6 + 1;
        bt[i] = bt1[i] + 2 + bt2[i];
        remaining[i] = bt[i];
    }

    printf("\nGANTT CHART\n");
    while (completed < n) {
        for (int i = 0; i < n; i++)
            if (at[i] == clock && !added[i]) {
                queue[rear++ % 20] = i;
                added[i] = 1;
            }

        if (front == rear) {
            printf("%d-%d Idle\n", clock, clock + 1);
            clock++;
            continue;
        }

        int p = queue[front++ % 20];
        int run = remaining[p] < quantum ? remaining[p] : quantum;
        printf("%d-%d P%d\n", clock, clock + run, pid[p]);

        /* Queue arrivals inside this slice in arrival order. */
        for (int tick = clock + 1; tick <= clock + run; tick++)
            for (int i = 0; i < n; i++)
                if (at[i] == tick) {
                    queue[rear++ % 20] = i;
                    added[i] = 1;
                }

        clock += run;
        remaining[p] -= run;
        if (remaining[p] == 0) {
            ct[p] = clock;
            completed++;
        } else {
            queue[rear++ % 20] = p;
        }
    }

    printf("\nProcess\tAT\tBT1\tI/O\tBT2\tCT\tWT\tTAT\n");
    for (int i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        printf("P%d\t%d\t%d\t2\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt1[i], bt2[i], ct[i], wt[i], tat[i]);
        wtavg += wt[i];
        tatavg += tat[i];
    }
    printf("Average waiting time = %.2f\n", wtavg / n);
    printf("Average turnaround time = %.2f\n", tatavg / n);
    return 0;
}
