#include <stdio.h>

int main() {
    printf("Name: Hafiz Faizan\nAG-NO: 2024-ag-9173\n");
    printf("Name: Muhammad Abdullah Khan\nAG-NO: 2024-ag-8550\n");
    printf("Name: Muhammad Zohaib\nAG-NO: 2024-ag-8881\n");
    printf("===========================================\n");

    int NP, NR;
    printf("Enter number of processes: ");
    scanf("%d", &NP);

    printf("Enter number of resources: ");
    scanf("%d", &NR);

    char P[NP], R[NR];

    // Process names
    for (int i = 0; i < NP; i++) {
        printf("Enter name of process %d: ", i + 1);
        scanf(" %c", &P[i]);
    }

    // Resource names
    for (int i = 0; i < NR; i++) {
        printf("Enter name of resource %d: ", i + 1);
        scanf(" %c", &R[i]);
    }

    int alloc[NP][NR];
    int req[NP][NR];
    int finish[NP];

    // USER FRIENDLY ALLOCATION INPUT
    printf("\n--- ALLOCATION INPUT ---\n");
    for (int i = 0; i < NP; i++) {
        for (int j = 0; j < NR; j++) {
            printf("Does process %c hold resource %c? (1=Yes, 0=No): ",
                   P[i], R[j]);
            scanf("%d", &alloc[i][j]);
        }
    }

    // USER FRIENDLY REQUEST INPUT
    printf("\n--- REQUEST INPUT ---\n");
    for (int i = 0; i < NP; i++) {
        for (int j = 0; j < NR; j++) {
            printf("Does process %c request resource %c? (1=Yes, 0=No): ",
                   P[i], R[j]);
            scanf("%d", &req[i][j]);
        }
        finish[i] = 0;
    }

    // DISPLAY RESOURCE ALLOCATION GRAPH
    printf("\n--- RESOURCE ALLOCATION GRAPH ---\n");
    for (int i = 0; i < NP; i++) {
        printf("Process %c holds: ", P[i]);
        for (int j = 0; j < NR; j++)
            if (alloc[i][j]) printf("%c ", R[j]);

        printf("| requests: ");
        for (int j = 0; j < NR; j++)
            if (req[i][j]) printf("%c ", R[j]);

        printf("\n");
    }

    // DEADLOCK DETECTION (Simple & Correct)
    int changed;
    do {
        changed = 0;
        for (int i = 0; i < NP; i++) {
            if (!finish[i]) {
                int canFinish = 1;
                for (int j = 0; j < NR; j++) {
                    if (req[i][j] == 1) {
                        canFinish = 0;
                        break;
                    }
                }
                if (canFinish) {
                    finish[i] = 1;
                    changed = 1;
                }
            }
        }
    } while (changed);

    // RESULT
    int deadlock = 0;
    printf("\n--- DEADLOCK STATUS ---\n");
    for (int i = 0; i < NP; i++) {
        if (!finish[i]) {
            printf("Process %c is DEADLOCKED\n", P[i]);
            deadlock = 1;
        }
    }

    if (!deadlock)
        printf("No deadlock detected.\n");

    return 0;
}
