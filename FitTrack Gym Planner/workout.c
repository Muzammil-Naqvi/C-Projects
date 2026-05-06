/**
 * @file workout.c
 * @brief This file has workout stuff for FitTrack
 * 
 * I made this for my school project
 * It has exercises and workout plans and things
 */

#include "fittrack.h"

// My exercise database - I looked these up online
typedef struct {
    const char *name;        // Name of exercise
    const char *category;    // Like push or pull
    const char *muscle;      // Which muscle it works
    const char *type;        // What type of exercise
    const char *level;       // How hard it is
} ExerciseDBEntry;

// Here's all the exercises I know about - I added a lot more!
static const ExerciseDBEntry EXERCISE_DB[] = {
    // ==================== PUSH EXERCISES ====================
    // Chest exercises (I like chest day!)
    {"Barbell Bench Press", "Push", "Chest", "Compound", "Intermediate"},
    {"Incline Dumbbell Press", "Push", "Chest", "Compound", "Intermediate"},
    {"Decline Bench Press", "Push", "Chest", "Compound", "Intermediate"},
    {"Dumbbell Bench Press", "Push", "Chest", "Compound", "Intermediate"},
    {"Cable Crossover", "Push", "Chest", "Isolation", "Beginner"},
    {"Pushups", "Push", "Chest", "Compound", "Beginner"},
    {"Cable Flys", "Push", "Chest", "Isolation", "Beginner"},
    {"Machine Chest Press", "Push", "Chest", "Compound", "Beginner"},
    {"Pec Deck Machine", "Push", "Chest", "Isolation", "Beginner"},
    {"Dips (Chest Version)", "Push", "Chest", "Compound", "Intermediate"},
    
    // Shoulders
    {"Overhead Press (Barbell)", "Push", "Shoulders", "Compound", "Intermediate"},
    {"Dumbbell Shoulder Press", "Push", "Shoulders", "Compound", "Intermediate"},
    {"Arnold Press", "Push", "Shoulders", "Compound", "Intermediate"},
    {"Lateral Raises", "Push", "Shoulders", "Isolation", "Beginner"},
    {"Front Raises", "Push", "Shoulders", "Isolation", "Beginner"},
    {"Upright Rows", "Push", "Shoulders", "Compound", "Intermediate"},
    {"Machine Shoulder Press", "Push", "Shoulders", "Compound", "Beginner"},
    {"Reverse Pec Deck", "Push", "Shoulders", "Isolation", "Beginner"},
    
    // Triceps (back of arm)
    {"Skullcrushers", "Push", "Triceps", "Isolation", "Intermediate"},
    {"Tricep Pushdowns", "Push", "Triceps", "Isolation", "Beginner"},
    {"Close-Grip Bench Press", "Push", "Triceps", "Compound", "Intermediate"},
    {"Overhead Tricep Extension", "Push", "Triceps", "Isolation", "Beginner"},
    {"Diamond Pushups", "Push", "Triceps", "Compound", "Intermediate"},
    {"Tricep Dips", "Push", "Triceps", "Compound", "Beginner"},
    {"Kickbacks", "Push", "Triceps", "Isolation", "Beginner"},
    
    // ==================== PULL EXERCISES ====================
    // Back - Upper back
    {"Pullups", "Pull", "Back", "Compound", "Intermediate"},
    {"Chinups", "Pull", "Back", "Compound", "Intermediate"},
    {"Lat Pulldowns", "Pull", "Back", "Compound", "Beginner"},
    {"Seated Cable Rows", "Pull", "Back", "Compound", "Beginner"},
    {"T-Bar Rows", "Pull", "Back", "Compound", "Intermediate"},
    
    // Back - Mid back
    {"Barbell Rows", "Pull", "Back", "Compound", "Intermediate"},
    {"Dumbbell Rows", "Pull", "Back", "Compound", "Intermediate"},
    {"Cable Rows", "Pull", "Back", "Compound", "Beginner"},
    {"Machine Rows", "Pull", "Back", "Compound", "Beginner"},
    
    // Back - Lower back
    {"Deadlift", "Pull", "Back", "Compound", "Advanced"},
    {"Romanian Deadlift", "Pull", "Back", "Compound", "Intermediate"},
    {"Good Mornings", "Pull", "Back", "Compound", "Advanced"},
    {"Back Extensions", "Pull", "Back", "Isolation", "Beginner"},
    
    // Back - Rear delts/traps
    {"Face Pulls", "Pull", "Shoulders", "Isolation", "Beginner"},
    {"Reverse Flyes", "Pull", "Shoulders", "Isolation", "Beginner"},
    {"Shrugs", "Pull", "Traps", "Isolation", "Beginner"},
    
    // Biceps (front of arm)
    {"Barbell Curls", "Pull", "Biceps", "Isolation", "Beginner"},
    {"Dumbbell Curls", "Pull", "Biceps", "Isolation", "Beginner"},
    {"Hammer Curls", "Pull", "Biceps", "Isolation", "Beginner"},
    {"Preacher Curls", "Pull", "Biceps", "Isolation", "Intermediate"},
    {"Concentration Curls", "Pull", "Biceps", "Isolation", "Beginner"},
    {"Cable Curls", "Pull", "Biceps", "Isolation", "Beginner"},
    {"Reverse Curls", "Pull", "Forearms", "Isolation", "Beginner"},
    
    // ==================== LEG EXERCISES ====================
    // Quadriceps (front of thighs)
    {"Barbell Squat", "Legs", "Quads", "Compound", "Advanced"},
    {"Front Squat", "Legs", "Quads", "Compound", "Advanced"},
    {"Leg Press", "Legs", "Quads", "Compound", "Beginner"},
    {"Hack Squat", "Legs", "Quads", "Compound", "Intermediate"},
    {"Goblet Squat", "Legs", "Quads", "Compound", "Beginner"},
    {"Lunges", "Legs", "Quads", "Compound", "Intermediate"},
    {"Walking Lunges", "Legs", "Quads", "Compound", "Intermediate"},
    {"Bulgarian Split Squats", "Legs", "Quads", "Compound", "Intermediate"},
    {"Leg Extensions", "Legs", "Quads", "Isolation", "Beginner"},
    {"Step-ups", "Legs", "Quads", "Compound", "Beginner"},
    
    // Hamstrings (back of thighs)
    {"Romanian Deadlift", "Legs", "Hams", "Compound", "Intermediate"},
    {"Stiff-Leg Deadlift", "Legs", "Hams", "Compound", "Intermediate"},
    {"Leg Curls", "Legs", "Hams", "Isolation", "Beginner"},
    {"Nordic Curls", "Legs", "Hams", "Compound", "Advanced"},
    {"Good Mornings", "Legs", "Hams", "Compound", "Intermediate"},
    
    // Glutes (butt)
    {"Hip Thrusts", "Legs", "Glutes", "Compound", "Intermediate"},
    {"Glute Bridge", "Legs", "Glutes", "Compound", "Beginner"},
    {"Cable Pull Through", "Legs", "Glutes", "Compound", "Intermediate"},
    {"Donkey Kicks", "Legs", "Glutes", "Isolation", "Beginner"},
    
    // Calves
    {"Standing Calf Raise", "Legs", "Calves", "Isolation", "Beginner"},
    {"Seated Calf Raise", "Legs", "Calves", "Isolation", "Beginner"},
    {"Calf Press", "Legs", "Calves", "Isolation", "Beginner"},
    
    // ==================== CORE EXERCISES ====================
    {"Plank", "Core", "Abs", "Isometric", "Beginner"},
    {"Side Plank", "Core", "Obliques", "Isometric", "Beginner"},
    {"Hanging Leg Raises", "Core", "Abs", "Isolation", "Advanced"},
    {"Leg Raises", "Core", "Abs", "Isolation", "Intermediate"},
    {"Russian Twists", "Core", "Obliques", "Isolation", "Intermediate"},
    {"Cable Crunches", "Core", "Abs", "Isolation", "Intermediate"},
    {"Ab Wheel Rollouts", "Core", "Abs", "Compound", "Advanced"},
    {"Mountain Climbers", "Core", "Abs", "Compound", "Beginner"},
    {"Bicycle Crunches", "Core", "Abs", "Isolation", "Beginner"},
    {"Flutter Kicks", "Core", "Abs", "Isolation", "Beginner"},
    {"V-Ups", "Core", "Abs", "Compound", "Advanced"},
    
    // ==================== CARDIO EXERCISES ====================
    {"Treadmill Run", "Cardio", "Full", "Cardio", "Beginner"},
    {"Stationary Bike", "Cardio", "Full", "Cardio", "Beginner"},
    {"Elliptical", "Cardio", "Full", "Cardio", "Beginner"},
    {"Rowing Machine", "Cardio", "Full", "Cardio", "Intermediate"},
    {"Stair Climber", "Cardio", "Full", "Cardio", "Intermediate"},
    {"Jump Rope", "Cardio", "Full", "Cardio", "Intermediate"},
    {"HIIT Sprints", "Cardio", "Full", "Cardio", "Advanced"},
    {"Burpees", "Cardio", "Full", "Plyo", "Advanced"},
    {"Box Jumps", "Cardio", "Full", "Plyo", "Intermediate"},
    {"Battle Ropes", "Cardio", "Full", "Cardio", "Intermediate"},
    {"Swimming", "Cardio", "Full", "Cardio", "Intermediate"},
    {"Jumping Jacks", "Cardio", "Full", "Cardio", "Beginner"}
};

// How many exercises we have
const int DB_COUNT = sizeof(EXERCISE_DB) / sizeof(EXERCISE_DB[0]);

// I'll declare these functions here because C needs it
float calculate1RM(float weight, int reps);
static int selectExerciseFromDB();
static void suggestWeights(Exercise *e, int level);
static void analyzePlanBalance(const WorkoutPlan *p);
static void addExerciseToPlan(WorkoutPlan *plan, const char *name, const char *muscle, int goal, int level, int sets);  // Added this line

// ================================================================
// 1RM Calculator (I found this formula online)
// ================================================================
float calculate1RM(float weight, int reps) {
    // Can't have negative reps
    if (reps <= 0) return 0.0f;
    
    // If it's already 1 rep, that's your max
    if (reps == 1) return weight;
    
    // Epley formula that my friend told me about
    // 1RM = weight × (1 + reps/30)
    float result = weight * (1.0f + ((float)reps / 30.0f));
    
    return result;
}

// ================================================================
// Let user pick an exercise from the list
// ================================================================
static int selectExerciseFromDB() {
    int choice;
    int i;
    
    // Keep asking until they pick something good
    while (1) {
        printf("\n=== PICK EXERCISE TYPE ===\n");
        printf("1. Push exercises (chest, shoulders, triceps)\n");
        printf("2. Pull exercises (back, biceps)\n");
        printf("3. Leg exercises\n");
        printf("4. Core & Cardio\n");
        printf("5. Never mind, go back\n");
        
        choice = getValidatedInt("Pick a number (1-5): ", 1, 5);
        
        // If they picked 5, cancel
        if (choice == 5) {
            return -1;  // -1 means they cancelled
        }
        
        // Show exercises for that category
        printf("\n=== EXERCISES ===\n");
        int count = 0;
        int exercise_numbers[100];  // Store which exercises match
        
        // Look through all exercises
        for (i = 0; i < DB_COUNT; i++) {
            int show_this_one = 0;
            
            // Check which category they picked
            if (choice == 1 && strcmp(EXERCISE_DB[i].category, "Push") == 0) {
                show_this_one = 1;
            }
            else if (choice == 2 && strcmp(EXERCISE_DB[i].category, "Pull") == 0) {
                show_this_one = 1;
            }
            else if (choice == 3 && strcmp(EXERCISE_DB[i].category, "Legs") == 0) {
                show_this_one = 1;
            }
            else if (choice == 4) {
                // Core or cardio
                if (strcmp(EXERCISE_DB[i].category, "Core") == 0 || 
                    strcmp(EXERCISE_DB[i].category, "Cardio") == 0) {
                    show_this_one = 1;
                }
            }
            
            // If we should show this exercise
            if (show_this_one) {
                // Save which exercise this is
                exercise_numbers[count] = i;
                count++;
                
                // Print it with a number
                printf("%d. %s", count, EXERCISE_DB[i].name);
                printf(" (works %s, %s level)\n", 
                       EXERCISE_DB[i].muscle, EXERCISE_DB[i].level);
            }
        }
        
        // If no exercises found
        if (count == 0) {
            printf("Hmm, no exercises found for that category.\n");
            continue;  // Go back to start of loop
        }
        
        // Ask which exercise they want
        int pick = getValidatedInt("Which exercise? (enter number): ", 1, count);
        
        // Return the actual exercise index
        return exercise_numbers[pick - 1];
    }
}

// ================================================================
// Suggest weights for an exercise (this is kind of guessing)
// ================================================================
static void suggestWeights(Exercise *e, int level) {
    // Don't suggest if no name
    if (strlen(e->name) == 0) {
        return;
    }
    
    // Start with a base weight
    float base = WEIGHT_BASE_BARBELL;  // 20kg for barbell
    
    // Check what kind of exercise it is
    if (strstr(e->name, "Dumbbell") != NULL) {
        base = WEIGHT_BASE_DUMBBELL;  // 10kg for dumbbells
    }
    
    // Bodyweight exercises are 0kg
    if (strstr(e->name, "Pushups") != NULL || 
        strstr(e->name, "Pullups") != NULL ||
        strstr(e->name, "Chinups") != NULL ||
        strstr(e->name, "Dips") != NULL ||
        strstr(e->name, "Plank") != NULL ||
        strstr(e->name, "Bodyweight") != NULL) {
        base = 0.0f;
    }
    
    // Squats and deadlifts are heavier
    if (strstr(e->name, "Squat") != NULL || 
        strstr(e->name, "Deadlift") != NULL) {
        base = WEIGHT_BASE_SQUAT;  // 40kg
    }
    
    // Adjust for user level
    float multiplier = 1.0f;  // Default (intermediate)
    
    if (level == 1) {        // Beginner
        multiplier = 0.8f;   // 80% of normal
    }
    else if (level == 3) {   // Advanced
        multiplier = 1.2f;   // 120% of normal
    }
    
    // Calculate suggested weight
    e->weight = base * multiplier;
    
    // Round to nearest 2.5kg (like real weight plates)
    if (e->weight > 0) {
        // This rounds it: weight / 2.5, round, then * 2.5
        e->weight = roundf(e->weight / PLATE_INCREMENT) * PLATE_INCREMENT;
    }
}

// ================================================================
// Check if a workout plan is balanced
// ================================================================
static void analyzePlanBalance(const WorkoutPlan *p) {
    // Can't analyze empty plan
    if (p->exerciseCount == 0) {
        printf("Plan is empty, nothing to analyze.\n");
        return;
    }
    
    // Counters for different types
    int push = 0, pull = 0, legs = 0, core = 0;
    int compound = 0, isolation = 0, other = 0;
    
    // Check each exercise
    for (int i = 0; i < p->exerciseCount; i++) {
        const char *name = p->exercises[i].name;  // Fixed: added const
        int found = 0;
        
        // Look in our database
        for (int j = 0; j < DB_COUNT; j++) {
            if (strcmp(name, EXERCISE_DB[j].name) == 0) {
                found = 1;
                
                // Count category
                if (strcmp(EXERCISE_DB[j].category, "Push") == 0) push++;
                else if (strcmp(EXERCISE_DB[j].category, "Pull") == 0) pull++;
                else if (strcmp(EXERCISE_DB[j].category, "Legs") == 0) legs++;
                else core++;
                
                // Count type
                if (strcmp(EXERCISE_DB[j].type, "Compound") == 0) compound++;
                else if (strcmp(EXERCISE_DB[j].type, "Isolation") == 0) isolation++;
                else other++;
                
                break;  // Found it, stop looking
            }
        }
        
        // If not in database, guess based on name
        if (!found) {
            if (strstr(name, "Press") || strstr(name, "Push")) {
                push++;
            }
            else if (strstr(name, "Row") || strstr(name, "Pull") || strstr(name, "Curl")) {
                pull++;
            }
            else if (strstr(name, "Squat") || strstr(name, "Leg") || strstr(name, "Lunge") ||
                     strstr(name, "Calf")) {
                legs++;
            }
            else {
                isolation++;  // Probably isolation
            }
        }
    }
    
    // Print the analysis
    printf("\n=== PLAN ANALYSIS ===\n");
    printf("Push exercises: %d\n", push);
    printf("Pull exercises: %d\n", pull);
    printf("Leg exercises:  %d\n", legs);
    printf("Core/Other:     %d\n", core);
    printf("\n");
    printf("Compound: %d, Isolation: %d, Other: %d\n", compound, isolation, other);
    
    // Give warnings if something looks wrong
    int problems = 0;
    
    if (push > 0 && pull == 0) {
        printf("! WARNING: You have push exercises but no pull exercises!\n");
        printf("  This could cause muscle imbalances.\n");
        problems++;
    }
    
    if (legs == 0 && (push + pull) > 2) {
        printf("! WARNING: No leg exercises? Don't skip leg day!\n");
        problems++;
    }
    
    if (compound == 0 && p->exerciseCount > 2) {
        printf("! TIP: Try adding some compound exercises like squats or bench press.\n");
        problems++;
    }
    
    if (problems == 0) {
        printf("✓ Plan looks good!\n");
    }
    
    printf("====================\n\n");
}

// ================================================================
// Show all workout plans
// ================================================================
void viewWorkoutPlans(const WorkoutPlan *plans, int count) {
    // Check if there are any plans
    if (count == 0) {
        printf("\nNo workout plans yet. Make one first!\n");
        return;
    }
    
    printf("\n========================================\n");
    printf("        ALL WORKOUT PLANS\n");
    printf("========================================\n\n");
    
    // Show each plan
    for (int i = 0; i < count; i++) {
        const WorkoutPlan *p = &plans[i];
        
        // Count total sets
        int total_sets = 0;
        for (int j = 0; j < p->exerciseCount; j++) {
            total_sets += p->exercises[j].sets;
        }
        
        // Show plan info
        printf("PLAN #%d: %s\n", i + 1, p->planName);
        printf("By: %s | Time: %d minutes\n", p->creatorName, p->estimatedDurationMin);
        printf("Exercises: %d | Total sets: %d\n", p->exerciseCount, total_sets);
        
        // Show exercises in this plan
        printf("----------------------------------------\n");
        printf("No.  Exercise                 Target     Sets x Reps  Rest\n");
        printf("----------------------------------------\n");
        
        for (int j = 0; j < p->exerciseCount; j++) {
            printf("%2d.  %-23s %-10s  %2d x %-3d    %3ds\n",
                   j + 1,
                   p->exercises[j].name,
                   p->exercises[j].bodyPart,
                   p->exercises[j].sets,
                   p->exercises[j].reps,
                   p->exercises[j].restSeconds);
        }
        
        printf("\n");
    }
    
    printf("========================================\n\n");
}

// ================================================================
// Make a new workout plan
// ================================================================
void createWorkoutPlan(WorkoutPlan *plans, int *count) {
    // Check if we can add more plans
    if (*count >= MAX_PLANS) {
        printf("Sorry, you can't make more plans. Maximum is %d.\n", MAX_PLANS);
        return;
    }
    
    // Get the new plan
    WorkoutPlan *new_plan = &plans[*count];
    
    // Clear it (set everything to 0)
    memset(new_plan, 0, sizeof(WorkoutPlan));
    
    printf("\n=== MAKE NEW WORKOUT PLAN ===\n");
    
    // Get plan name
    printf("What do you want to call this plan? ");
    getStringInput(new_plan->planName, MAX_STR_LEN);
    
    // Get creator name
    printf("Who is making this plan? ");
    getStringInput(new_plan->creatorName, MAX_STR_LEN);
    
    printf("\nNow let's add exercises to your plan.\n");
    printf("You can add up to %d exercises.\n", MAX_EXERCISES_PER_PLAN);
    
    // Add exercises until user stops or hits max
    while (new_plan->exerciseCount < MAX_EXERCISES_PER_PLAN) {
        printf("\n--- Exercise #%d ---\n", new_plan->exerciseCount + 1);
        printf("1. Pick from exercise list\n");
        printf("2. Make up your own exercise\n");
        printf("3. Done adding exercises\n");
        
        int choice = getValidatedInt("What do you want to do? ", 1, 3);
        
        // If they're done
        if (choice == 3) {
            break;
        }
        
        // Get the exercise slot
        Exercise *ex = &new_plan->exercises[new_plan->exerciseCount];
        memset(ex, 0, sizeof(Exercise));  // Clear it first
        
        if (choice == 1) {
            // Pick from list
            int db_index = selectExerciseFromDB();
            
            if (db_index == -1) {
                printf("OK, cancelled.\n");
                continue;
            }
            
            // Copy exercise info from database
            strncpy(ex->name, EXERCISE_DB[db_index].name, MAX_STR_LEN - 1);
            ex->name[MAX_STR_LEN - 1] = '\0';
            
            strncpy(ex->bodyPart, EXERCISE_DB[db_index].muscle, MAX_STR_LEN - 1);
            ex->bodyPart[MAX_STR_LEN - 1] = '\0';
            
            strncpy(ex->difficulty, EXERCISE_DB[db_index].level, MAX_STR_LEN - 1);
            ex->difficulty[MAX_STR_LEN - 1] = '\0';
            
            strcpy(ex->equipment, "Standard");
        }
        else if (choice == 2) {
            // Make custom exercise
            printf("Exercise name: ");
            getStringInput(ex->name, MAX_STR_LEN);
            
            printf("What muscle does it work? ");
            getStringInput(ex->bodyPart, MAX_STR_LEN);
            
            strcpy(ex->difficulty, "Custom");
            strcpy(ex->equipment, "Custom");
        }
        
        // Get sets and reps
        ex->sets = getValidatedInt("How many sets? (1-10): ", 1, 10);
        ex->reps = getValidatedInt("How many reps per set? (1-100): ", 1, 100);
        ex->restSeconds = getValidatedInt("Rest time between sets (seconds): ", 0, 600);
        
        // Ask about weight
        printf("Do you want a weight suggestion? (y/n): ");
        char answer;
        scanf(" %c", &answer);
        clearInputBuffer();
        
        if (answer == 'y' || answer == 'Y') {
            suggestWeights(ex, 2);  // Default to intermediate
            printf("Suggested weight: %.1f kg\n", ex->weight);
        }
        else {
            ex->weight = getValidatedFloat("What weight? (kg): ", 0, 500);
        }
        
        // Move to next exercise slot
        new_plan->exerciseCount++;
        
        printf("Added exercise!\n");
    }
    
    // Calculate how long the workout will take
    // Start with 5 minutes for warmup
    new_plan->estimatedDurationMin = 5;
    
    for (int i = 0; i < new_plan->exerciseCount; i++) {
        Exercise *ex = &new_plan->exercises[i];
        
        // Estimate: each rep takes 4 seconds, plus rest time
        float time_for_exercise = ((ex->reps * 4 + ex->restSeconds) * ex->sets) / 60.0f;
        
        // Round up and add
        new_plan->estimatedDurationMin += (int)ceilf(time_for_exercise);
    }
    
    // Increment plan count
    (*count)++;
    
    printf("\n=== PLAN CREATED! ===\n");
    printf("Your plan '%s' has been saved.\n", new_plan->planName);
    printf("It has %d exercises and should take about %d minutes.\n", 
           new_plan->exerciseCount, new_plan->estimatedDurationMin);
    
    // Analyze the plan
    analyzePlanBalance(new_plan);
    
    waitForUser();
}

// ================================================================
// Edit an existing workout plan
// ================================================================
void editWorkoutPlan(WorkoutPlan *plans, int count) {
    // Check if there are plans to edit
    if (count == 0) {
        printf("No plans to edit. Make one first!\n");
        return;
    }
    
    // Show plans and let user pick one
    viewWorkoutPlans(plans, count);
    int plan_num = getValidatedInt("Which plan do you want to edit? (enter number): ", 1, count);
    
    WorkoutPlan *plan = &plans[plan_num - 1];
    
    // Editing menu
    int editing = 1;
    while (editing) {
        printf("\n=== EDITING: %s ===\n", plan->planName);
        printf("1. Change plan name\n");
        printf("2. Add an exercise\n");
        printf("3. Remove an exercise\n");
        printf("4. Change an exercise\n");
        printf("5. Check if plan is balanced\n");
        printf("6. Done editing\n");
        
        int choice = getValidatedInt("What do you want to do? ", 1, 6);
        
        if (choice == 6) {
            editing = 0;
            printf("Done editing.\n");
        }
        else if (choice == 1) {
            // Change name
            printf("New name for this plan: ");
            getStringInput(plan->planName, MAX_STR_LEN);
            printf("Name changed!\n");
        }
        else if (choice == 2) {
            // Add exercise
            if (plan->exerciseCount >= MAX_EXERCISES_PER_PLAN) {
                printf("Plan is full! Can't add more exercises.\n");
                continue;
            }
            
            // Pick exercise from list
            int db_index = selectExerciseFromDB();
            if (db_index == -1) {
                printf("Cancelled.\n");
                continue;
            }
            
            // Get the exercise slot
            Exercise *ex = &plan->exercises[plan->exerciseCount];
            memset(ex, 0, sizeof(Exercise));
            
            // Copy from database
            strncpy(ex->name, EXERCISE_DB[db_index].name, MAX_STR_LEN - 1);
            ex->name[MAX_STR_LEN - 1] = '\0';
            
            strncpy(ex->bodyPart, EXERCISE_DB[db_index].muscle, MAX_STR_LEN - 1);
            ex->bodyPart[MAX_STR_LEN - 1] = '\0';
            
            strncpy(ex->difficulty, EXERCISE_DB[db_index].level, MAX_STR_LEN - 1);
            ex->difficulty[MAX_STR_LEN - 1] = '\0';
            
            strcpy(ex->equipment, "Standard");
            
            // Default values
            ex->sets = 3;
            ex->reps = 10;
            ex->weight = 20.0f;
            ex->restSeconds = 60;
            
            plan->exerciseCount++;
            printf("Added exercise! Use 'Change an exercise' to adjust it.\n");
        }
        else if (choice == 3) {
            // Remove exercise
            if (plan->exerciseCount == 0) {
                printf("Plan is empty, nothing to remove.\n");
                continue;
            }
            
            // Show exercises
            printf("Exercises in this plan:\n");
            for (int i = 0; i < plan->exerciseCount; i++) {
                printf("%d. %s\n", i + 1, plan->exercises[i].name);
            }
            
            int remove_num = getValidatedInt("Which exercise to remove? (enter number): ", 1, plan->exerciseCount);
            
            // Shift everything down
            for (int i = remove_num - 1; i < plan->exerciseCount - 1; i++) {
                plan->exercises[i] = plan->exercises[i + 1];
            }
            
            // Clear the last one
            memset(&plan->exercises[plan->exerciseCount - 1], 0, sizeof(Exercise));
            
            plan->exerciseCount--;
            printf("Exercise removed.\n");
        }
        else if (choice == 4) {
            // Change exercise
            if (plan->exerciseCount == 0) {
                printf("Plan is empty, nothing to change.\n");
                continue;
            }
            
            // Show exercises
            printf("Exercises in this plan:\n");
            for (int i = 0; i < plan->exerciseCount; i++) {
                printf("%d. %s\n", i + 1, plan->exercises[i].name);
            }
            
            int change_num = getValidatedInt("Which exercise to change? (enter number): ", 1, plan->exerciseCount);
            Exercise *ex = &plan->exercises[change_num - 1];
            
            // Change sets, reps, weight
            ex->sets = getValidatedInt("New number of sets: ", 1, 20);
            ex->reps = getValidatedInt("New number of reps: ", 1, 100);
            ex->weight = getValidatedFloat("New weight (kg): ", 0, 500);
            
            printf("Exercise updated!\n");
        }
        else if (choice == 5) {
            // Check balance
            analyzePlanBalance(plan);
            waitForUser();
        }
        
        // Recalculate time after edits
        plan->estimatedDurationMin = 5;
        for (int i = 0; i < plan->exerciseCount; i++) {
            Exercise *ex = &plan->exercises[i];
            float time_for_exercise = ((ex->reps * 4 + ex->restSeconds) * ex->sets) / 60.0f;
            plan->estimatedDurationMin += (int)ceilf(time_for_exercise);
        }
    }
}

// ================================================================
// Delete a workout plan
// ================================================================
void deleteWorkoutPlan(WorkoutPlan *plans, int *count) {
    if (*count == 0) {
        printf("No plans to delete.\n");
        return;
    }
    
    // Show plans
    viewWorkoutPlans(plans, *count);
    
    int plan_num = getValidatedInt("Which plan to delete? (0 to cancel): ", 0, *count);
    
    if (plan_num == 0) {
        printf("Cancelled.\n");
        return;
    }
    
    // Confirm
    printf("Are you SURE you want to delete '%s'? (y/n): ", plans[plan_num - 1].planName);
    char confirm;
    scanf(" %c", &confirm);
    clearInputBuffer();
    
    if (confirm != 'y' && confirm != 'Y') {
        printf("OK, not deleting.\n");
        return;
    }
    
    // Shift all plans down
    for (int i = plan_num - 1; i < *count - 1; i++) {
        plans[i] = plans[i + 1];
    }
    
    (*count)--;
    printf("Plan deleted.\n");
    
    waitForUser();
}

// ================================================================
// Helper function to add exercises for smart workout
// ================================================================
static void addExerciseToPlan(WorkoutPlan *plan, const char *name, const char *muscle, 
                             int goal, int level, int sets) {
    // Check if we can add more
    if (plan->exerciseCount >= MAX_EXERCISES_PER_PLAN) {
        return;
    }
    
    Exercise *ex = &plan->exercises[plan->exerciseCount];
    memset(ex, 0, sizeof(Exercise));
    
    // Set name and muscle
    strncpy(ex->name, name, MAX_STR_LEN - 1);
    ex->name[MAX_STR_LEN - 1] = '\0';
    
    strncpy(ex->bodyPart, muscle, MAX_STR_LEN - 1);
    ex->bodyPart[MAX_STR_LEN - 1] = '\0';
    
    // Set reps based on goal
    if (goal == 1) {        // Muscle building (hypertrophy)
        ex->reps = 8;
        ex->restSeconds = 60;
    }
    else if (goal == 2) {   // Strength
        ex->reps = 5;
        ex->restSeconds = 120;  // Longer rest for strength
    }
    else {                  // Endurance
        ex->reps = 12;
        ex->restSeconds = 45;
    }
    
    ex->sets = sets;
    
    // Set difficulty based on level
    if (level == 1) {
        strcpy(ex->difficulty, "Beginner");
    }
    else if (level == 2) {
        strcpy(ex->difficulty, "Intermediate");
    }
    else {
        strcpy(ex->difficulty, "Advanced");
    }
    
    strcpy(ex->equipment, "Standard Gym");
    
    plan->exerciseCount++;
}

// ================================================================
// Make a smart workout (FIXED VERSION - now gives proper splits!)
// ================================================================
void generateSmartWorkout(WorkoutPlan *plans, int *count) {
    // Check if we can add more
    if (*count >= MAX_PLANS) {
        printf("Can't make more plans, storage is full.\n");
        return;
    }
    
    printf("\n=== SMART WORKOUT MAKER ===\n");
    printf("I'll help you make a workout plan!\n\n");
    
    // Ask questions
    printf("What's your main goal?\n");
    printf("1. Build muscle (get bigger)\n");
    printf("2. Get stronger (lift heavier)\n");
    printf("3. Build endurance (go longer)\n");
    int goal = getValidatedInt("Pick 1-3: ", 1, 3);
    
    printf("\nHow experienced are you?\n");
    printf("1. Beginner (less than 6 months)\n");
    printf("2. Intermediate (6-18 months)\n");
    printf("3. Advanced (2+ years)\n");
    int level = getValidatedInt("Pick 1-3: ", 1, 3);
    
    printf("\nHow many days per week?\n");
    printf("1. 3 days (full body each time)\n");
    printf("2. 4 days (upper/lower split)\n");
    printf("3. 6 days (push/pull/legs)\n");
    int days = getValidatedInt("Pick 1-3: ", 1, 3);
    
    // NEW: Ask which specific workout day for splits
    int day_type = 0;  // 0 = not needed, 1 = upper/push, 2 = lower/pull, 3 = legs
    
    if (days == 2) {  // Upper/Lower split
        printf("\nIs this for an Upper or Lower body day?\n");
        printf("1. Upper body (chest, back, shoulders, arms)\n");
        printf("2. Lower body (legs, glutes)\n");
        day_type = getValidatedInt("Pick 1-2: ", 1, 2);
    }
    else if (days == 3) {  // PPL split
        printf("\nIs this for a Push, Pull, or Legs day?\n");
        printf("1. Push day (chest, shoulders, triceps)\n");
        printf("2. Pull day (back, biceps)\n");
        printf("3. Legs day (quads, hamstrings, glutes)\n");
        day_type = getValidatedInt("Pick 1-3: ", 1, 3);
    }
    
    // Make the new plan
    WorkoutPlan *new_plan = &plans[*count];
    memset(new_plan, 0, sizeof(WorkoutPlan));
    
    // Set creator to "Smart Maker"
    strcpy(new_plan->creatorName, "Smart Maker");
    
    // Generate the right workout based on days and day_type
    if (days == 1) {
        // ========== 3 DAYS/WEEK - FULL BODY ==========
        if (goal == 1) strcpy(new_plan->planName, "Full Body Muscle Builder");
        else if (goal == 2) strcpy(new_plan->planName, "Full Body Strength");
        else strcpy(new_plan->planName, "Full Body Endurance");
        
        // Full body should have exercises for all major muscle groups
        addExerciseToPlan(new_plan, "Barbell Squat", "Quads", goal, level, 3);
        addExerciseToPlan(new_plan, "Barbell Bench Press", "Chest", goal, level, 3);
        addExerciseToPlan(new_plan, "Barbell Rows", "Back", goal, level, 3);
        addExerciseToPlan(new_plan, "Overhead Press (Barbell)", "Shoulders", goal, level, 3);
        addExerciseToPlan(new_plan, "Lunges", "Quads", goal, level, 2);
        addExerciseToPlan(new_plan, "Pullups", "Back", goal, level, 2);
        addExerciseToPlan(new_plan, "Plank", "Abs", goal, level, 3);
        
        if (level > 1) {
            addExerciseToPlan(new_plan, "Barbell Curls", "Biceps", goal, level, 2);
            addExerciseToPlan(new_plan, "Tricep Pushdowns", "Triceps", goal, level, 2);
        }
    }
    else if (days == 2) {
        // ========== 4 DAYS/WEEK - UPPER/LOWER SPLIT ==========
        if (day_type == 1) {  // UPPER BODY DAY
            if (goal == 1) strcpy(new_plan->planName, "Upper Body Muscle");
            else if (goal == 2) strcpy(new_plan->planName, "Upper Body Strength");
            else strcpy(new_plan->planName, "Upper Body Endurance");
            
            // Upper body: chest, back, shoulders, arms
            addExerciseToPlan(new_plan, "Barbell Bench Press", "Chest", goal, level, 4);
            addExerciseToPlan(new_plan, "Pullups", "Back", goal, level, 3);
            addExerciseToPlan(new_plan, "Overhead Press (Barbell)", "Shoulders", goal, level, 3);
            addExerciseToPlan(new_plan, "Dumbbell Rows", "Back", goal, level, 3);
            addExerciseToPlan(new_plan, "Incline Dumbbell Press", "Chest", goal, level, 3);
            addExerciseToPlan(new_plan, "Face Pulls", "Shoulders", goal, level, 3);
            addExerciseToPlan(new_plan, "Barbell Curls", "Biceps", goal, level, 3);
            addExerciseToPlan(new_plan, "Tricep Pushdowns", "Triceps", goal, level, 3);
        }
        else {  // LOWER BODY DAY (day_type == 2)
            if (goal == 1) strcpy(new_plan->planName, "Lower Body Muscle");
            else if (goal == 2) strcpy(new_plan->planName, "Lower Body Strength");
            else strcpy(new_plan->planName, "Lower Body Endurance");
            
            // Lower body: quads, hamstrings, glutes, calves
            addExerciseToPlan(new_plan, "Barbell Squat", "Quads", goal, level, 4);
            addExerciseToPlan(new_plan, "Romanian Deadlift", "Hams", goal, level, 3);
            addExerciseToPlan(new_plan, "Leg Press", "Quads", goal, level, 3);
            addExerciseToPlan(new_plan, "Leg Curls", "Hams", goal, level, 3);
            addExerciseToPlan(new_plan, "Hip Thrusts", "Glutes", goal, level, 3);
            addExerciseToPlan(new_plan, "Walking Lunges", "Quads", goal, level, 3);
            addExerciseToPlan(new_plan, "Standing Calf Raise", "Calves", goal, level, 4);
            addExerciseToPlan(new_plan, "Plank", "Abs", goal, level, 3);
        }
    }
    else {  // days == 3
        // ========== 6 DAYS/WEEK - PUSH/PULL/LEGS SPLIT ==========
        if (day_type == 1) {  // PUSH DAY
            if (goal == 1) strcpy(new_plan->planName, "Push Day - Muscle");
            else if (goal == 2) strcpy(new_plan->planName, "Push Day - Strength");
            else strcpy(new_plan->planName, "Push Day - Endurance");
            
            // Push: chest, shoulders, triceps
            addExerciseToPlan(new_plan, "Barbell Bench Press", "Chest", goal, level, 4);
            addExerciseToPlan(new_plan, "Overhead Press (Barbell)", "Shoulders", goal, level, 3);
            addExerciseToPlan(new_plan, "Incline Dumbbell Press", "Chest", goal, level, 3);
            addExerciseToPlan(new_plan, "Lateral Raises", "Shoulders", goal, level, 4);
            addExerciseToPlan(new_plan, "Tricep Pushdowns", "Triceps", goal, level, 3);
            addExerciseToPlan(new_plan, "Close-Grip Bench Press", "Triceps", goal, level, 3);
            addExerciseToPlan(new_plan, "Cable Flys", "Chest", goal, level, 3);
        }
        else if (day_type == 2) {  // PULL DAY
            if (goal == 1) strcpy(new_plan->planName, "Pull Day - Muscle");
            else if (goal == 2) strcpy(new_plan->planName, "Pull Day - Strength");
            else strcpy(new_plan->planName, "Pull Day - Endurance");
            
            // Pull: back, biceps, rear delts
            addExerciseToPlan(new_plan, "Pullups", "Back", goal, level, 4);
            addExerciseToPlan(new_plan, "Barbell Rows", "Back", goal, level, 4);
            addExerciseToPlan(new_plan, "Lat Pulldowns", "Back", goal, level, 3);
            addExerciseToPlan(new_plan, "Face Pulls", "Shoulders", goal, level, 3);
            addExerciseToPlan(new_plan, "Barbell Curls", "Biceps", goal, level, 4);
            addExerciseToPlan(new_plan, "Hammer Curls", "Biceps", goal, level, 3);
            addExerciseToPlan(new_plan, "Shrugs", "Traps", goal, level, 3);
        }
        else {  // LEGS DAY (day_type == 3)
            if (goal == 1) strcpy(new_plan->planName, "Legs Day - Muscle");
            else if (goal == 2) strcpy(new_plan->planName, "Legs Day - Strength");
            else strcpy(new_plan->planName, "Legs Day - Endurance");
            
            // Legs: quads, hamstrings, glutes, calves
            addExerciseToPlan(new_plan, "Barbell Squat", "Quads", goal, level, 5);
            addExerciseToPlan(new_plan, "Romanian Deadlift", "Hams", goal, level, 4);
            addExerciseToPlan(new_plan, "Leg Press", "Quads", goal, level, 4);
            addExerciseToPlan(new_plan, "Leg Curls", "Hams", goal, level, 4);
            addExerciseToPlan(new_plan, "Walking Lunges", "Quads", goal, level, 3);
            addExerciseToPlan(new_plan, "Hip Thrusts", "Glutes", goal, level, 3);
            addExerciseToPlan(new_plan, "Standing Calf Raise", "Calves", goal, level, 5);
            addExerciseToPlan(new_plan, "Leg Extensions", "Quads", goal, level, 3);
        }
    }
    
    // Suggest weights for all exercises
    for (int i = 0; i < new_plan->exerciseCount; i++) {
        suggestWeights(&new_plan->exercises[i], level);
    }
    
    // Calculate time
    new_plan->estimatedDurationMin = 10;  // Warmup
    for (int i = 0; i < new_plan->exerciseCount; i++) {
        Exercise *ex = &new_plan->exercises[i];
        float time_for_exercise = ((ex->reps * 4 + ex->restSeconds) * ex->sets) / 60.0f;
        new_plan->estimatedDurationMin += (int)ceilf(time_for_exercise);
    }
    
    // Increment plan count
    (*count)++;
    
    printf("\n=== WORKOUT CREATED! ===\n");
    printf("I made a workout called: %s\n", new_plan->planName);
    printf("It has %d exercises.\n", new_plan->exerciseCount);
    
    analyzePlanBalance(new_plan);
    waitForUser();
}

// ================================================================
// Log a completed workout
// ================================================================
void logCompletedWorkout(const WorkoutPlan *plan) {
    printf("\n=== LOG YOUR WORKOUT ===\n");
    printf("You're doing: %s\n\n", plan->planName);
    
    char log_entry[512];
    float total_volume = 0;
    int total_sets = 0;
    float best_1rm = 0;
    char best_exercise[50] = "None";
    int logged_count = 0;
    
    // Go through each exercise
    for (int i = 0; i < plan->exerciseCount; i++) {
        const Exercise *target = &plan->exercises[i];
        
        printf("Exercise %d/%d: %s\n", i + 1, plan->exerciseCount, target->name);
        printf("Plan says: %d sets x %d reps @ %.1f kg\n", 
               target->sets, target->reps, target->weight);
        
        printf("Did you do this exercise? (y/n): ");
        char did_it;
        scanf(" %c", &did_it);
        clearInputBuffer();
        
        if (did_it != 'y' && did_it != 'Y') {
            printf("OK, skipped.\n\n");
            continue;
        }
        
        // Get actual data
        int actual_sets = getValidatedInt("How many sets did you actually do? (1-10): ", 1, 10);
        int actual_reps = getValidatedInt("Average reps per set: ", 0, 500);
        float actual_weight = getValidatedFloat("What weight did you use? (kg): ", 0, 1000);
        int rpe = getValidatedInt("How hard was it? (1-10, 10=max): ", 1, 10);
        
        // Optional notes
        printf("Any notes? (press Enter to skip): ");
        char notes[100];
        fgets(notes, sizeof(notes), stdin);
        if (notes[strlen(notes) - 1] == '\n') {
            notes[strlen(notes) - 1] = '\0';
        }
        
        // Calculate stuff
        float volume = actual_sets * actual_reps * actual_weight;
        float estimated_1rm = calculate1RM(actual_weight, actual_reps);
        
        // Add to totals
        total_volume += volume;
        total_sets += actual_sets;
        logged_count++;
        
        // Check if this is new best
        if (estimated_1rm > best_1rm) {
            best_1rm = estimated_1rm;
            strncpy(best_exercise, target->name, sizeof(best_exercise) - 1);
            best_exercise[sizeof(best_exercise) - 1] = '\0';
        }
        
        // Make log entry
        snprintf(log_entry, sizeof(log_entry),
                "Plan: %s | Exercise: %s | %d sets x %d reps @ %.1fkg (RPE %d)",
                plan->planName, target->name, actual_sets, actual_reps, actual_weight, rpe);
        
        // Save to file
        saveLogEntry(log_entry);
        
        printf("Logged! Volume: %.0f kg, Est. 1RM: %.1f kg\n\n", volume, estimated_1rm);
    }
    
    // Show summary
    printf("\n=== WORKOUT COMPLETE! ===\n");
    printf("Total volume lifted: %.0f kg\n", total_volume);
    printf("Total sets: %d\n", total_sets);
    printf("Best exercise (estimated 1RM): %s @ %.1f kg\n", best_exercise, best_1rm);
    
    // Give a rating
    if (total_volume > 15000) {
        printf("Rating: ELITE! Amazing workout!\n");
    }
    else if (total_volume > 8000) {
        printf("Rating: Advanced. Great job!\n");
    }
    else if (total_volume > 3000) {
        printf("Rating: Intermediate. Good work!\n");
    }
    else {
        printf("Rating: Beginner. Keep going!\n");
    }
    
    waitForUser();
}

// ================================================================
// Show workout advice
// ================================================================
void generateWorkoutAdvice() {
    int choice;
    
    while (1) {
        printf("\n=== WORKOUT ADVICE ===\n");
        printf("What do you want to know about?\n");
        printf("1. What RPE, 1RM, and Volume mean\n");
        printf("2. How to get stronger (progressive overload)\n");
        printf("3. How to recover after workouts\n");
        printf("4. How to avoid injuries\n");
        printf("5. Go back to main menu\n");
        
        choice = getValidatedInt("Pick 1-5: ", 1, 5);
        
        if (choice == 5) {
            break;
        }
        
        printf("\n");
        
        if (choice == 1) {
            printf("RPE (Rate of Perceived Exertion):\n");
            printf("  How hard an exercise feels. 1 is easy, 10 is maximum effort.\n");
            printf("  Usually you want RPE 7-9 for most exercises.\n\n");
            
            printf("1RM (One Rep Max):\n");
            printf("  The most weight you can lift for 1 repetition.\n");
            printf("  We estimate it using a formula: 1RM = weight × (1 + reps/30)\n\n");
            
            printf("Volume:\n");
            printf("  Total weight lifted in a workout.\n");
            printf("  Volume = sets × reps × weight\n");
            printf("  Higher volume usually means more muscle growth.\n");
        }
        else if (choice == 2) {
            printf("PROGRESSIVE OVERLOAD:\n");
            printf("  To get stronger or bigger, you need to do MORE over time.\n\n");
            printf("  Ways to do it:\n");
            printf("  1. Increase the weight you lift\n");
            printf("  2. Do more repetitions with the same weight\n");
            printf("  3. Do more sets of an exercise\n");
            printf("  4. Rest less between sets\n");
            printf("  5. Work out more often\n");
        }
        else if (choice == 3) {
            printf("RECOVERY IS IMPORTANT:\n");
            printf("  Your muscles grow when you REST, not when you work out!\n\n");
            printf("  Tips for good recovery:\n");
            printf("  - Sleep 7-9 hours every night\n");
            printf("  - Eat enough protein (about 0.8g per pound of bodyweight)\n");
            printf("  - Wait 48 hours before working the same muscle again\n");
            printf("  - Drink plenty of water\n");
            printf("  - Stretch after workouts\n");
        }
        else if (choice == 4) {
            printf("AVOIDING INJURIES:\n");
            printf("  It's better to be safe than sorry!\n\n");
            printf("  Safety tips:\n");
            printf("  - Always warm up before lifting heavy\n");
            printf("  - Use proper form, even if it means using lighter weights\n");
            printf("  - Don't increase weight too fast\n");
            printf("  - If something hurts (not just sore), stop doing it\n");
            printf("  - Use a spotter for heavy lifts\n");
        }
        
        waitForUser();
    }
}