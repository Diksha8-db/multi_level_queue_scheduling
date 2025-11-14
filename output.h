#ifndef OUTPUT_H
#define OUTPUT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "input.h"

/* Gantt segment for compact printing */
typedef struct {
    int pid;
    int start;
    int end; 
} GanttSeg;

#define MAX_GANTT_SEGS 4096

static GanttSeg gantt_segs[MAX_GANTT_SEGS];
static int gantt_seg_count = 0;

static inline void gantt_add_segment(int pid, int start, int end) {
    if (gantt_seg_count > 0) {
        GanttSeg *last = &gantt_segs[gantt_seg_count - 1];
        if (last->pid == pid && last->end == start) {
            /* merge contiguous segments of same pid */
            last->end = end;
            return;
        }
    }
    if (gantt_seg_count >= MAX_GANTT_SEGS) return;
    gantt_segs[gantt_seg_count].pid = pid;
    gantt_segs[gantt_seg_count].start = start;
    gantt_segs[gantt_seg_count].end = end;
    gantt_seg_count++;
}

static inline void gantt_reset() {
    gantt_seg_count = 0;
}

/* Print compact Gantt chart */
static inline void print_gantt_compact() {
    if (gantt_seg_count == 0) return;
    printf("\n======================= GANTT CHART ======================\n");
    /* Print time markers */
    printf("\nTime:   ");
    for (int i = 0; i < gantt_seg_count; ++i) {
        printf("%4d", gantt_segs[i].start);
    }
    printf("%4d\n", gantt_segs[gantt_seg_count - 1].end);

    /* Print bars */
    printf("        ");
    for (int i = 0; i < gantt_seg_count; ++i) {
        int width = gantt_segs[i].end - gantt_segs[i].start;
        int chars = (width > 0) ? width : 1;
        /* print representation compressed: "| Pn " */
        printf("| P%-2d ", gantt_segs[i].pid);
    }
    printf("|\n");
    printf("\n=========================================================\n");
}

/* Print process table: includes original and final queue */
static inline void print_process_table(Process p[], int n) {
    printf("\n==================== PROCESS TABLE ====================\n");
    printf("PID\tAT\tBT\tCT\tTAT\tWT\tOrig_Queue\tFinal_Queue\n");
    printf("\n------------------------------------------------------\n");
    for (int i = 0; i < n; ++i) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%s\t%s\n",
            p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt,
            p[i].queue_original == 0 ? "FG" : "BG",
            p[i].queue_current == 0 ? "FG" : "BG"
        );
    }
    printf("\n------------------------------------------------------\n");
}

/* Print averages */
static inline void print_averages(Process p[], int n) {
    double sum_tat = 0.0, sum_wt = 0.0;
    for (int i = 0; i < n; ++i) {
        sum_tat += p[i].tat;
        sum_wt += p[i].wt;
    }
    printf("\nAverage Turnaround Time = %.2f\n", sum_tat / n);
    printf("\nAverage Waiting Time    = %.2f\n", sum_wt / n);
}

#endif 
