#include "input.h"
#include "output.h"
#include "summary.h"

void scheduler_run(Process p[], int n, int tq, int aging_threshold) {
    int time = 0;
    int completed = 0;

    summary_reset();
    gantt_reset();

    while (completed < n) {
        int progressed = 0;

        // Log arrivals
        for (int i = 0; i < n; i++) {
            if (p[i].at == time) {
                summary_add_arrival(p[i].pid, p[i].queue_current == 0 ? "FG" : "BG", time);
            }
        }

        // 1) Foreground RR
        for (int i = 0; i < n; i++) {
            if (p[i].queue_current == 0 && p[i].rt > 0 && p[i].at <= time) {
                int exec = (p[i].rt >= tq) ? tq : p[i].rt;
                int start = time, end = time + exec;

                summary_add_execution(p[i].pid, start, end, "FG (RR)");
                gantt_add_segment(p[i].pid, start, end);

                time = end;
                p[i].rt -= exec;
                progressed = 1;

                // Aging for BG
                for (int k = 0; k < n; k++) {
                    if (p[k].queue_current == 1 && p[k].rt > 0 && p[k].at <= time) {
                        p[k].waiting_for_aging += exec;
                        if (p[k].waiting_for_aging >= aging_threshold) {
                            p[k].queue_current = 0;
                            p[k].waiting_for_aging = 0;
                            summary_add_movement(p[k].pid, "BG", "FG", time);
                        }
                    }
                }

                if (p[i].rt == 0) {
                    p[i].ct = time;
                    p[i].tat = p[i].ct - p[i].at;
                    p[i].wt = p[i].tat - p[i].bt;
                    summary_add_completion(p[i].pid, time);
                    completed++;
                }

                break; // restart scanning FG from beginning
            }
        }

        if (progressed) continue;

        // 2) Background FCFS (1 time unit)
        for (int i = 0; i < n; i++) {
            if (p[i].queue_current == 1 && p[i].rt > 0 && p[i].at <= time) {
                int start = time, end = time + 1;

                summary_add_execution(p[i].pid, start, end, "BG (FCFS)");
                gantt_add_segment(p[i].pid, start, end);

                time = end;
                p[i].rt -= 1;
                progressed = 1;

                // Aging for other BG
                for (int k = 0; k < n; k++) {
                    if (k != i && p[k].queue_current == 1 && p[k].rt > 0 && p[k].at <= time) {
                        p[k].waiting_for_aging += 1;
                        if (p[k].waiting_for_aging >= aging_threshold) {
                            p[k].queue_current = 0;
                            p[k].waiting_for_aging = 0;
                            summary_add_movement(p[k].pid, "BG", "FG", time);
                        }
                    }
                }

                if (p[i].rt == 0) {
                    p[i].ct = time;
                    p[i].tat = p[i].ct - p[i].at;
                    p[i].wt = p[i].tat - p[i].bt;
                    summary_add_completion(p[i].pid, time);
                    completed++;
                }
                break;
            }
        }

        if (!progressed) {
            // CPU idle
            time++;
        }
    }

    // Print final outputs
    print_process_table(p, n);
    print_gantt_compact();
    print_averages(p, n);
    summary_print();
}

int main() {
    Process p[MAX_PROC];
    int n, tq, aging_threshold;

    read_input(p, &n, &tq, &aging_threshold);

    scheduler_run(p, n, tq, aging_threshold);

    return 0;
}
