#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>

#define MAX_PROC 128

typedef struct {
    int pid;
    int at;    // arrival time
    int bt;    // burst time
    int rt;    // remaining time
    int ct;    // completion time
    int tat;   // turnaround time
    int wt;    // waiting time

    int queue_original; // 0 = FG, 1 = BG
    int queue_current;  // may change due to aging

    int waiting_for_aging; // accumulated waiting (for aging)
} Process;

/*
  Reads input from stdin using prompts.
  Format:
    - number of processes (n)
    - time quantum (tq)
    - aging threshold (aging)
    - then n process details (pid arrival burst queueOriginal)
*/
static inline void read_input(Process p[], int *n, int *tq, int *aging) {
    printf("Enter number of processes:\n");
    if (scanf("%d", n) != 1) return;

    printf("Enter time quantum for RR:\n");
    if (scanf("%d", tq) != 1) return;

    printf("Enter aging threshold:\n");
    if (scanf("%d", aging) != 1) return;

    printf("\nEnter the following data : \n\n");
    for (int i = 0; i < *n; i++) {
        printf("Enter PID for Process %d : ", (i + 1));
        scanf("%d", &p[i].pid);

        printf("Enter Arrival time for Process %d : ", (i + 1));
        scanf("%d", &p[i].at);

        printf("Enter Burst time for Process %d : ", (i + 1));
        scanf("%d", &p[i].bt);

        printf("Enter Queue (0 = Foreground, 1 = Background) for Process %d : ", (i + 1));
        scanf("%d", &p[i].queue_original);

        p[i].queue_current = p[i].queue_original;
        p[i].rt = p[i].bt;
        p[i].ct = p[i].tat = p[i].wt = 0;
        p[i].waiting_for_aging = 0;
        printf("\n");
    }
}

#endif 
