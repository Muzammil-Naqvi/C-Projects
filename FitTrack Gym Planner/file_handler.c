/**
 * @file file_handler.c
 * @brief Handles file I/O for saving/loading plans, logs, and diet data.
 */
#include "fittrack.h"

// PLAN IO
int savePlansToFile(WorkoutPlan plans[], int count) {
    FILE *fp = fopen(PLAN_FILE, "w");
    if (fp == NULL) {
        printf(" >> [ERROR] Could not open %s for writing.\n", PLAN_FILE);
        return -1;
    }

    fprintf(fp, "%d\n", count);

    for (int i = 0; i < count; i++) {
        if (fprintf(fp, "%s|%s|%d|%d\n", 
            plans[i].planName, plans[i].creatorName, 
            plans[i].exerciseCount, plans[i].estimatedDurationMin) < 0) {
            fclose(fp);
            return -1;
        }

        for (int j = 0; j < plans[i].exerciseCount; j++) {
            if (fprintf(fp, "%s|%s|%s|%s|%d|%d|%.2f|%d\n",
                plans[i].exercises[j].name,
                plans[i].exercises[j].bodyPart,
                plans[i].exercises[j].difficulty,
                plans[i].exercises[j].equipment,
                plans[i].exercises[j].sets,
                plans[i].exercises[j].reps,
                plans[i].exercises[j].weight,
                plans[i].exercises[j].restSeconds) < 0) {
                fclose(fp);
                return -1;
            }
        }
    }
    fclose(fp);
    return 0;  // Success
}

int loadPlansFromFile(WorkoutPlan plans[]) {
    FILE *fp = fopen(PLAN_FILE, "r");
    if (fp == NULL) {
        // File doesn't exist yet, that's OK
        return 0;
    }

    int totalPlans = 0;
    if (fscanf(fp, "%d\n", &totalPlans) != 1) {
        fclose(fp);
        return 0;
    }

    if (totalPlans > MAX_PLANS) {
        printf(" >> [WARNING] File contains %d plans, truncating to %d.\n", totalPlans, MAX_PLANS);
        totalPlans = MAX_PLANS;
    }

    for (int i = 0; i < totalPlans; i++) {
        memset(&plans[i], 0, sizeof(WorkoutPlan));
        
        // Read plan header
        if (fscanf(fp, " %99[^|]|%99[^|]|%d|%d\n", 
            plans[i].planName, plans[i].creatorName, 
            &plans[i].exerciseCount, &plans[i].estimatedDurationMin) != 4) {
             printf(" >> [WARNING] File corruption detected at plan %d. Stopping load.\n", i);
             fclose(fp);
             return i;  // Return how many plans were successfully loaded
        }
        
        if (plans[i].exerciseCount > MAX_EXERCISES_PER_PLAN) {
            printf(" >> [WARNING] Plan %d has too many exercises (%d), truncating.\n", 
                   i, plans[i].exerciseCount);
            plans[i].exerciseCount = MAX_EXERCISES_PER_PLAN;
        }
        
        for (int j = 0; j < plans[i].exerciseCount; j++) {
            Exercise *ex = &plans[i].exercises[j];
            memset(ex, 0, sizeof(Exercise));
            
            if (fscanf(fp, " %99[^|]|%99[^|]|%99[^|]|%99[^|]|%d|%d|%f|%d\n",
                ex->name, ex->bodyPart, ex->difficulty, ex->equipment,
                &ex->sets, &ex->reps, &ex->weight, &ex->restSeconds) != 8) {
                printf(" >> [WARNING] File corruption detected at exercise %d. Stopping load.\n", j);
                fclose(fp);
                return i;
            }
        }
    }
    fclose(fp);
    return totalPlans;
}

// LOGBOOK IO
void saveLogEntry(char *entry) {
    FILE *fp = fopen(LOG_FILE, "a");
    if (!fp) {
        printf(" >> [ERROR] Cannot open log file.\n");
        return;
    }
    
    char date[20];
    char timeStr[10];
    time_t t = time(NULL);
    if (t == (time_t)-1) {
        strcpy(date, "1970-01-01");
        strcpy(timeStr, "00:00");
    } else {
        struct tm tm = *localtime(&t);
        snprintf(date, sizeof(date), "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
        snprintf(timeStr, sizeof(timeStr), "%02d:%02d", tm.tm_hour, tm.tm_min);
    }

    fprintf(fp, "[%s %s] %s\n", date, timeStr, entry);
    fclose(fp);
}

void viewLogbook() {
    FILE *fp = fopen(LOG_FILE, "r");
    if (!fp) {
        printf("\n >> No workout history found.\n");
        waitForUser();
        return;
    }
    
    char line[512];
    int lineCount = 0;
    printf("\n================ WORKOUT HISTORY ================\n");
    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
        lineCount++;
    }
    
    if (lineCount == 0) {
        printf("No workout logs found.\n");
    }
    
    printf("=================================================\n");
    fclose(fp);
    waitForUser();
}

// DIET IO
int saveMealToFile(Meal *meal) {
    FILE *fp = fopen(DIET_FILE, "a");
    if (!fp) {
        printf(" >> [ERROR] Cannot open diet log.\n");
        return -1;
    }
    
    int result = fprintf(fp, "%s|%s|%s|%d|%.2f|%.2f|%.2f\n", 
        meal->date, meal->type, meal->description, 
        meal->calories, meal->protein, meal->carbs, meal->fats);
    
    fclose(fp);
    return (result < 0) ? -1 : 0;
}

void getDailyMacros(char *targetDate, int *cals, float *p, float *c, float *f) {
    FILE *fp = fopen(DIET_FILE, "r");
    if (!fp) return;
    
    char fDate[20], type[MAX_STR_LEN], desc[MAX_LONG_STR];
    int cal; 
    float pro, carb, fat;

    while (fscanf(fp, " %19[^|]|%99[^|]|%254[^|]|%d|%f|%f|%f\n", 
           fDate, type, desc, &cal, &pro, &carb, &fat) == 7) {
        
        if (strcmp(fDate, targetDate) == 0) {
            *cals += cal;
            *p += pro;
            *c += carb;
            *f += fat;
        }
    }
    fclose(fp);
}

void printDietFile() {
    FILE *fp = fopen(DIET_FILE, "r");
    if (!fp) { 
        printf(" >> Diet log is empty.\n"); 
        waitForUser();
        return; 
    }
    
    char line[512];
    int lineCount = 0;
    printf("\n================ DIET LOGBOOK ================\n");
    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
        lineCount++;
    }
    
    if (lineCount == 0) {
        printf("No diet entries found.\n");
    }
    
    printf("==============================================\n");
    fclose(fp);
    waitForUser();
}