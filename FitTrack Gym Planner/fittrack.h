#ifndef FITTRACK_H
#define FITTRACK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

// Configuration Constants
#define MAX_STR_LEN 100
#define MAX_LONG_STR 255
#define MAX_EXERCISES_PER_PLAN 50
#define MAX_PLANS 100
#define PLAN_FILE "plans_data.txt"
#define LOG_FILE "workout_logbook.txt"
#define DIET_FILE "diet_tracker_log.txt"

// Weight suggestion constants
#define WEIGHT_BASE_BARBELL 20.0f
#define WEIGHT_BASE_DUMBBELL 10.0f
#define WEIGHT_BASE_SQUAT 40.0f
#define PLATE_INCREMENT 2.5f

// Data Structures

/**
 * @brief Represents a single exercise within a plan.
 */
typedef struct {
    char name[MAX_STR_LEN];
    char bodyPart[MAX_STR_LEN];      // e.g., Chest, Back, Legs
    char difficulty[MAX_STR_LEN];    // Beginner, Intermediate, Advanced
    char equipment[MAX_STR_LEN];     // Dumbbells, Barbell, Machine, None
    int sets;
    int reps;
    float weight;                    // Recommended weight in kg
    int restSeconds;                 // Recommended rest time
} Exercise;

/**
 * @brief Represents a complete workout routine.
 */
typedef struct {
    char planName[MAX_STR_LEN];
    char creatorName[MAX_STR_LEN];   // "User" or "FitTrack AI"
    Exercise exercises[MAX_EXERCISES_PER_PLAN];
    int exerciseCount;
    int estimatedDurationMin;        // Calculated automatically
} WorkoutPlan;

/**
 * @brief Represents a single meal entry for the diet tracker.
 */
typedef struct {
    char date[20];                   // Format: YYYY-MM-DD
    char type[MAX_STR_LEN];          // Breakfast, Lunch, Dinner, Snack
    char description[MAX_LONG_STR];  // e.g., "Chicken Breast and Rice"
    int calories;
    float protein;
    float carbs;
    float fats;
} Meal;

// Function Prototypes

// Module: utils.c (Helper Functions)
void clearInputBuffer();
void getStringInput(char *buffer, int size);
int getValidatedInt(const char *prompt, int min, int max);
float getValidatedFloat(const char *prompt, float min, float max);
void trimWhitespace(char *str);
void getCurrentDate(char *buffer);
void waitForUser();

// Module: file_handler.c (Data Persistence)
int savePlansToFile(WorkoutPlan plans[], int count);  // Changed to return int
int loadPlansFromFile(WorkoutPlan plans[]);
void saveLogEntry(char *entry);
void viewLogbook();
int saveMealToFile(Meal *meal);  // Changed to return int
void getDailyMacros(char *targetDate, int *cals, float *p, float *c, float *f);
void printDietFile();

// Module: workout.c (Workout Logic)
void createWorkoutPlan(WorkoutPlan *plans, int *count);
void deleteWorkoutPlan(WorkoutPlan *plans, int *count);
void viewWorkoutPlans(const WorkoutPlan *plans, int count);
void generateSmartWorkout(WorkoutPlan *plans, int *count);
void generateWorkoutAdvice();
void logCompletedWorkout(const WorkoutPlan *plan);
void editWorkoutPlan(WorkoutPlan *plans, int count);
static float calculate1RM(float weight, int reps);  // Made visible for testing

//Module: diet.c
void runDietCoach();
void logMeal();
void viewDailySummary();
void viewDietHistory();

#endif