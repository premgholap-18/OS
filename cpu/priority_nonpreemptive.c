#include <stdio.h>
#include <stdlib.h>

#define MAX 50
#define IO 2

int main(void)
{
    int n, time = 0, done = 0;
    int arrival[MAX], first[MAX], second[MAX], left[MAX], ready[MAX];
    int phase[MAX] = {0}, completion[MAX];
    int priority[MAX];
    double total_wait = 0, total_turn = 0;

    printf("Enter number of processes:\n");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX)
        return 1;

    printf("Enter arrival time, first burst and priority (smaller number wins) for each process:\n");
    for (int i = 0; i < n; i++) {
        if (scanf("%d%d%d", &arrival[i], &first[i], &priority[i]) != 3 || arrival[i] < 0 || first[i] < 1)
            return 1;
        ready[i] = arrival[i];
        left[i] = first[i];
        second[i] = rand() % 5 + 1;
    }

    puts("Gantt chart (start-end process)");
    while (done < n) {
        int p = -1;
        for (int i = 0; i < n; i++) {
            if (phase[i] != 2 && ready[i] <= time &&
                (p == -1 || priority[i] < priority[p] ||
                 (priority[i] == priority[p] && ready[i] < ready[p])))
                p = i;
        }

        if (p == -1) {
            printf("%d-%d Idle\n", time, time + 1);
            time++;
            continue;
        }

        int run = left[p];
        printf("%d-%d P%d\n", time, time + run, p + 1);
        time += run;
        left[p] -= run;

        if (left[p] == 0) {
            if (phase[p] == 0) {
                phase[p] = 1;
                ready[p] = time + IO;
                left[p] = second[p];
            } else {
                phase[p] = 2;
                completion[p] = time;
                done++;
            }
        }
    }

    puts("Process  AT  CPU1  CPU2  CT  TAT  WT");
    for (int i = 0; i < n; i++) {
        int turn = completion[i] - arrival[i];
        int wait = turn - first[i] - second[i] - IO;
        printf("P%d       %d   %d     %d     %d   %d    %d\n",
               i + 1, arrival[i], first[i], second[i], completion[i], turn, wait);
        total_wait += wait;
        total_turn += turn;
    }
    printf("Average waiting time: %.2f\n", total_wait / n);
    printf("Average turnaround time: %.2f\n", total_turn / n);
    return 0;
}
