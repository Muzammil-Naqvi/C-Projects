
#include "fittrack.h"

int main() {
    // Loading Phase before allocation
    printf("\nInitializing FitTrack CLI...\n");

    // Dynamic Memory Allocation
    WorkoutPlan *plans = (WorkoutPlan *)malloc(MAX_PLANS * sizeof(WorkoutPlan));
    
    if (plans == NULL) {
        printf("[CRITICAL ERROR] Memory allocation failed. System exiting.\n");
        return 1;
    }

    int planCount = loadPlansFromFile(plans);
    printf(" >> System loaded. %d Workout Plans found.\n", planCount);

    int choice = 0;

    // Main Loop
    while (1) {
        printf("\n===========================================\n");
        printf("          FITTRACK CLI MAIN MENU           \n");
        printf("===========================================\n");
        printf(" 1. Workout Planner (Create/Edit/Delete)\n");
        printf(" 2. Start Workout Session (Logger)\n");
        printf(" 3. Diet & Nutrition Tracker\n");
        printf(" 4. View Logbook (Workout History)\n");
        printf(" 5. Exit System\n");
        printf("===========================================\n");
        
        choice = getValidatedInt("Enter Selection: ", 1, 5);

        if (choice == 5) {
            printf("\nSaving Data...\n");
            if (savePlansToFile(plans, planCount) == 0) {
                printf(" >> Data saved successfully.\n");
            } else {
                printf(" >> Warning: Could not save all data.\n");
            }
            
            // Freeing memory before exit to prevent leaks
            free(plans);
            plans = NULL;  // Good practice
            printf("Exiting FitTrack. Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1: { 
                int sub = 0;
                while (sub != 7) {
                    printf("\n--- WORKOUT MANAGEMENT ---\n");
                    printf("1. View All Plans\n");
                    printf("2. Create New Custom Plan\n");
                    printf("3. AI Plan Generator (Smart)\n");
                    printf("4. Edit Plan\n");
                    printf("5. Delete Plan\n");
                    printf("6. Get General Advice\n");
                    printf("7. Back to Main Menu\n");
                    sub = getValidatedInt("Select: ", 1, 7);

                    if (sub == 1) viewWorkoutPlans(plans, planCount);
                    else if (sub == 2) createWorkoutPlan(plans, &planCount);
                    else if (sub == 3) generateSmartWorkout(plans, &planCount);
                    else if (sub == 4) editWorkoutPlan(plans, planCount);
                    else if (sub == 5) deleteWorkoutPlan(plans, &planCount);
                    else if (sub == 6) generateWorkoutAdvice();
                }
                break;
            }

            case 2: { 
                if (planCount == 0) {
                    printf(" >> No plans available to log.\n");
                    waitForUser();
                } else {
                    viewWorkoutPlans(plans, planCount);
                    int id = getValidatedInt("Enter Plan Number to Log: ", 1, planCount);
                    logCompletedWorkout(&plans[id - 1]);
                }
                break;
            }

            case 3: { 
                int sub = 0;
                while (sub != 5) {
                    printf("\n--- DIET TRACKER ---\n");
                    printf("1. Run Diet Coach (Calculate Macros)\n");
                    printf("2. Log a Meal\n");
                    printf("3. View Today's Summary\n");
                    printf("4. View All Diet History\n");
                    printf("5. Back to Main Menu\n");
                    sub = getValidatedInt("Select: ", 1, 5);

                    if (sub == 1) runDietCoach();
                    else if (sub == 2) logMeal();
                    else if (sub == 3) viewDailySummary();
                    else if (sub == 4) viewDietHistory();
                }
                break;
            }

            case 4:
                viewLogbook();
                break;
        }
    }

    return 0;
}