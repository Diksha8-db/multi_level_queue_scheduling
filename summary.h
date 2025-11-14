#ifndef SUMMARY_H
#define SUMMARY_H

#include <stdio.h>
#include <string.h>

#define SUMMARY_MAX_LOGS 1024
#define SUMMARY_STRLEN 128

typedef enum { S_EXECUTE, S_MOVE, S_ARRIVE, S_COMPLETE } SummaryType;

typedef struct {
    SummaryType type;
    int t_start;
    int t_end; // for events use same start==end
    int pid;
    char note[SUMMARY_STRLEN];
} SummaryEntry;

static SummaryEntry summary_logs[SUMMARY_MAX_LOGS];
static int summary_count = 0;

static inline void summary_reset() {
    summary_count = 0;
}

static inline void summary_add_execution(int pid, int start, int end, const char *queueName) {
    if (summary_count >= SUMMARY_MAX_LOGS) return;
    summary_logs[summary_count].type = S_EXECUTE;
    summary_logs[summary_count].pid = pid;
    summary_logs[summary_count].t_start = start;
    summary_logs[summary_count].t_end = end;
    snprintf(summary_logs[summary_count].note, SUMMARY_STRLEN, "executed in %s", queueName);
    summary_count++;
}

static inline void summary_add_movement(int pid, const char *fromQ, const char *toQ, int time) {
    if (summary_count >= SUMMARY_MAX_LOGS) return;
    summary_logs[summary_count].type = S_MOVE;
    summary_logs[summary_count].pid = pid;
    summary_logs[summary_count].t_start = time;
    summary_logs[summary_count].t_end = time;
    snprintf(summary_logs[summary_count].note, SUMMARY_STRLEN, "moved from %s to %s due to aging", fromQ, toQ);
    summary_count++;
}

static inline void summary_add_arrival(int pid, const char *toQ, int time) {
    if (summary_count >= SUMMARY_MAX_LOGS) return;
    summary_logs[summary_count].type = S_ARRIVE;
    summary_logs[summary_count].pid = pid;
    summary_logs[summary_count].t_start = time;
    summary_logs[summary_count].t_end = time;
    snprintf(summary_logs[summary_count].note, SUMMARY_STRLEN, "arrived and inserted into %s", toQ);
    summary_count++;
}

static inline void summary_add_completion(int pid, int time) {
    if (summary_count >= SUMMARY_MAX_LOGS) return;
    summary_logs[summary_count].type = S_COMPLETE;
    summary_logs[summary_count].pid = pid;
    summary_logs[summary_count].t_start = time;
    summary_logs[summary_count].t_end = time;
    snprintf(summary_logs[summary_count].note, SUMMARY_STRLEN, "completed execution");
    summary_count++;
}

static inline void summary_print() {
    printf("\n==================== EXECUTION SUMMARY ====================\n");
    printf("\n");

    for (int i = 0; i < summary_count; ++i) {
        SummaryEntry *e = &summary_logs[i];
        if (e->t_start == e->t_end) {
            printf("Time %-3d: Process P%d %s\n", e->t_start, e->pid, e->note);
            printf("\n");
        } else {
            printf("From t=%-3d to t=%-3d: Process P%d %s\n", e->t_start, e->t_end, e->pid, e->note);
            printf("\n");
        }
    }
    printf("\n===========================================================\n");
}

#endif