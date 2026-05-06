/**
 * @file diet.c
 * @brief Handles logic for diet coaching and meal tracking.
 */
#include "fittrack.h"

void runDietCoach() {
    printf("\n--- PERSONAL DIET COACH ---\n");
    printf("We will calculate your BMR and TDEE.\n");

    float weight = getValidatedFloat("Enter Weight (kg): ", 30, 250);
    float height = getValidatedFloat("Enter Height (cm): ", 100, 250);
    int age = getValidatedInt("Enter Age: ", 10, 100);
    int gender = getValidatedInt("Gender (1=Male, 2=Female): ", 1, 2);
    int activity = getValidatedInt("Activity Level (1=Sedentary, 2=Moderate, 3=Active): ", 1, 3);

    // Mifflin-St Jeor Equation (uses kg and cm)
    float bmr = (10 * weight) + (6.25 * height) - (5 * age);
    if (gender == 1) bmr += 5; 
    else bmr -= 161;

    float tdee = bmr;
    if (activity == 1) tdee *= 1.2;
    else if (activity == 2) tdee *= 1.55;
    else tdee *= 1.725;

    printf("\n--- YOUR RESULTS ---\n");
    printf("BMR (Basal Metabolic Rate): %.0f kcal\n", bmr);
    printf("TDEE (Maintenance Calories): %.0f kcal\n", tdee);
    printf("\nRecommended Macros (40%%P / 30%%C / 30%%F):\n");
    printf("Protein: %.0fg\n", (tdee * 0.4) / 4);
    printf("Carbs:   %.0fg\n", (tdee * 0.3) / 4);
    printf("Fats:    %.0fg\n", (tdee * 0.3) / 9);
    
    waitForUser();
}

void logMeal() {
    Meal m;
    memset(&m, 0, sizeof(Meal));  // Initialize struct
    getCurrentDate(m.date);

    printf("\n--- LOG NEW MEAL ---\n");
    printf("Meal Type (Breakfast/Lunch...): "); 
    getStringInput(m.type, MAX_STR_LEN);
    printf("Description: "); 
    getStringInput(m.description, MAX_LONG_STR);
    
    m.calories = getValidatedInt("Calories: ", 0, 5000);
    m.protein = getValidatedFloat("Protein (g): ", 0, 500);
    m.carbs = getValidatedFloat("Carbs (g): ", 0, 500);
    m.fats = getValidatedFloat("Fats (g): ", 0, 500);

    if (saveMealToFile(&m) == 0) {
        printf(" >> Meal Logged for %s.\n", m.date);
    } else {
        printf(" >> Error: Could not save meal.\n");
    }
}

void viewDailySummary() {
    char date[20];
    getCurrentDate(date);
    
    int totalCals = 0;
    float totalP = 0, totalC = 0, totalF = 0;

    getDailyMacros(date, &totalCals, &totalP, &totalC, &totalF);

    printf("\n--- SUMMARY FOR TODAY (%s) ---\n", date);
    printf("Calories: %d\n", totalCals);
    printf("Protein:  %.1fg\n", totalP);
    printf("Carbs:    %.1fg\n", totalC);
    printf("Fats:     %.1fg\n", totalF);
    
    if (totalCals == 0) printf("\n(No meals logged today)\n");
    waitForUser();
}

void viewDietHistory() {
    printDietFile();
}
