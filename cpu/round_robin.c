#include <stdio.h>
#include <stdlib.h>

#define MAX 50
#define IO 2

int main(void)
{
    int n, time = 0, done = 0;
    int arrival[MAX], first[MAX], second[MAX], left[MAX], ready[MAX];
    int phase[MAX] = {0}, completion[MAX];
    int quantum;
    double total_wait = 0, total_turn = 0;

    printf("Enter number of processes and quantum:\n");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX)
        return 1;
    if (scanf("%d", &quantum) != 1 || quantum < 1)
        return 1;
    printf("Enter arrival time and first burst for each process:\n");
    for (int i = 0; i < n; i++) {
        if (scanf("%d%d", &arrival[i], &first[i]) != 2 || arrival[i] < 0 || first[i] < 1)
            return 1;
        ready[i] = arrival[i];
        left[i] = first[i];
        second[i] = rand() % 5 + 1;
    }

    puts("Gantt chart (start-end process)");
    int queue[MAX], front = 0, rear = 0;
    int p = -1, requeue = -1, slice = 0, start = 0;

    while (done < n) {
        for (int i = 0; i < n; i++)
            if (ready[i] == time)
                queue[rear++ % MAX] = i;

        if (requeue != -1) {
            queue[rear++ % MAX] = requeue;
            requeue = -1;
        }

        if (p == -1) {
            if (front == rear) {
                printf("%d-%d Idle\n", time, time + 1);
                time++;
                continue;
            }
            p = queue[front++ % MAX];
            slice = quantum;
            start = time;
        }

        left[p]--;
        slice--;
        time++;

        if (left[p] == 0 || slice == 0) {
            printf("%d-%d P%d\n", start, time, p + 1);
            if (left[p] > 0)
                requeue = p;
            else if (left[p] == 0) {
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
            p = -1;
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
