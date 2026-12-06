#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FILE_NAME "sense_records.dat"
#define RESPONSE_SIZE 500
#define DATE_SIZE 30
#define CATEGORY_SIZE 30
#define NOTIFICATION_SIZE 150

typedef struct {
    int id;
    char date[DATE_SIZE];
    char category[CATEGORY_SIZE];
    char notification[NOTIFICATION_SIZE];
} SenseRecord;

/* Function declarations */
static void childCheckIn(void);
static void parentNotifications(void);
static void viewNotifications(void);
static void displayMenu(void);
static void getDateTime(char date[], size_t size);
static void convertToLower(char text[]);
static int analyseEmotion(const char response[]);
static void generateSupport(int category);
static void saveNotification(void);
static int getTotalRecords(void);
static int readMenuChoice(const char *prompt);
static void removeNewline(char text[]);

/* Remove the trailing newline left by fgets, if present. */
static void removeNewline(char text[])
{
    text[strcspn(text, "\n")] = '\0';
}

/* Convert text to lowercase safely. */
static void convertToLower(char text[])
{
    size_t i;
    for (i = 0; text[i] != '\0'; i++) {
        text[i] = (char)tolower((unsigned char)text[i]);
    }
}

/* Read a menu choice as a complete line, avoiding scanf input issues. */
static int readMenuChoice(const char *prompt)
{
    char line[100];
    char *end;
    long value;

    printf("%s", prompt);
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return -1;
    }
    removeNewline(line);

    value = strtol(line, &end, 10);
    while (*end != '\0' && isspace((unsigned char)*end)) {
        end++;
    }
    if (end == line || *end != '\0' || value < 1 || value > 3) {
        return 0;
    }
    return (int)value;
}

/* Get the current local date and time. */
static void getDateTime(char date[], size_t size)
{
    time_t now = time(NULL);
    struct tm *currentTime = localtime(&now);

    if (currentTime != NULL) {
        if (strftime(date, size, "%d-%m-%Y %H:%M", currentTime) == 0) {
            snprintf(date, size, "%s", "Date unavailable");
        }
    } else {
        snprintf(date, size, "%s", "Date unavailable");
    }
}

/* Classify the response using simple keyword matching.
   0 = Neutral, 1 = Positive, 2 = Needs Support. */
static int analyseEmotion(const char response[])
{
    char text[RESPONSE_SIZE];
    static const char *const difficultKeywords[] = {
        "sad", "bad", "stress", "upset", "worried", "lonely",
        "scared", "angry", "cry", "betrayed", "bully", "pressure",
        "problem", "fight"
    };
    static const char *const positiveKeywords[] = {
        "happy", "good", "great", "excited", "enjoyed"
    };
    size_t i;

    snprintf(text, sizeof(text), "%s", response);
    convertToLower(text);

    for (i = 0; i < sizeof(difficultKeywords) / sizeof(difficultKeywords[0]); i++) {
        if (strstr(text, difficultKeywords[i]) != NULL) {
            return 2;
        }
    }
    for (i = 0; i < sizeof(positiveKeywords) / sizeof(positiveKeywords[0]); i++) {
        if (strstr(text, positiveKeywords[i]) != NULL) {
            return 1;
        }
    }
    return 0;
}

/* Display an encouraging message for the detected category. */
static void generateSupport(int category)
{
    printf("\n----- SENSE SUPPORT -----\n");
    if (category == 2) {
        printf("It is okay to have difficult days.\n");
        printf("Your feelings matter.\n");
        printf("Take your time. You deserve to be heard.\n");
        printf("Consider talking to someone you trust.\n");
    } else if (category == 1) {
        printf("That is wonderful!\n");
        printf("Keep enjoying the little moments.\n");
        printf("Thank you for sharing your happiness!\n");
    } else {
        printf("Thank you for sharing your day.\n");
        printf("Every day is different.\n");
        printf("Take care of yourself!\n");
    }
}

/* Count the parent notifications stored in the binary data file. */
static int getTotalRecords(void)
{
    FILE *fp = fopen(FILE_NAME, "rb");
    SenseRecord record;
    int count = 0;

    if (fp == NULL) {
        return 0;
    }
    while (fread(&record, sizeof(record), 1, fp) == 1) {
        count++;
    }
    fclose(fp);
    return count;
}

/* Save only a general notification; the child's response is not stored. */
static void saveNotification(void)
{
    FILE *fp = fopen(FILE_NAME, "ab");
    SenseRecord record = {0};

    if (fp == NULL) {
        printf("\nUnable to save notification.\n");
        return;
    }

    record.id = getTotalRecords() + 1;
    getDateTime(record.date, sizeof(record.date));
    snprintf(record.category, sizeof(record.category), "%s", "Needs Support");
    snprintf(record.notification, sizeof(record.notification), "%s",
             "Your child had a difficult day and may need emotional support.");

    if (fwrite(&record, sizeof(record), 1, fp) == 1) {
        printf("\nParent notification generated successfully!\n");
    } else {
        printf("\nError saving notification.\n");
    }
    fclose(fp);
}

/* Child daily check-in. The entered response is analyzed in memory only. */
static void childCheckIn(void)
{
    char response[RESPONSE_SIZE];
    int category;

    printf("\n========== CHILD CHECK-IN ==========\n");
    printf("\nHow was your day?\n");
    printf("Are you feeling happy, sad, or worried?\n");
    printf("\nShare your feelings: ");

    if (fgets(response, sizeof(response), stdin) == NULL) {
        printf("Unable to read response.\n");
        return;
    }
    removeNewline(response);

    if (response[0] == '\0') {
        printf("\nPlease enter your response.\n");
        return;
    }

    category = analyseEmotion(response);
    printf("\nYour response has been received.\n");
    generateSupport(category);
    if (category == 2) {
        saveNotification();
    }
    printf("\n====================================\n");
}

/* Display saved parent notifications. */
static void viewNotifications(void)
{
    FILE *fp = fopen(FILE_NAME, "rb");
    SenseRecord record;
    int count = 0;

    printf("\n======= PARENT NOTIFICATIONS =======\n");
    if (fp == NULL) {
        printf("\nNo notifications available.\n");
        return;
    }

    while (fread(&record, sizeof(record), 1, fp) == 1) {
        printf("\nNotification ID: %d\n", record.id);
        printf("Date: %s\n", record.date);
        printf("Status: %s\n", record.category);
        printf("Message: %s\n", record.notification);
        count++;
    }

    if (count == 0) {
        printf("\nNo notifications available.\n");
    }
    printf("\nTotal notifications: %d\n", count);
    fclose(fp);
    printf("\n====================================\n");
}

/* Parent-side menu. */
static void parentNotifications(void)
{
    int choice;

    do {
        printf("\n======= PARENT APPLICATION =======\n");
        printf("1. View Notifications\n");
        printf("2. Total Notifications\n");
        printf("3. Back to Main Menu\n");

        choice = readMenuChoice("\nEnter your choice: ");
        if (choice == -1) {
            return;
        }

        switch (choice) {
            case 1:
                viewNotifications();
                break;
            case 2:
                printf("\nTotal notifications: %d\n", getTotalRecords());
                break;
            case 3:
                printf("\nReturning to main menu...\n");
                break;
            default:
                printf("\nInvalid choice. Try again.\n");
        }
    } while (choice != 3);
}

/* Main application menu. */
static void displayMenu(void)
{
    int choice;

    do {
        printf("\n\n====================================\n");
        printf("          WELCOME TO SENSE          \n");
        printf("====================================\n");
        printf("1. Child Daily Check-in\n");
        printf("2. Parent Application\n");
        printf("3. Exit\n");

        choice = readMenuChoice("\nEnter your choice: ");
        if (choice == -1) {
            printf("\nInput ended. Goodbye.\n");
            return;
        }

        switch (choice) {
            case 1:
                childCheckIn();
                break;
            case 2:
                parentNotifications();
                break;
            case 3:
                printf("\nThank you for using SENSE!\n");
                break;
            default:
                printf("\nInvalid choice. Try again.\n");
        }
    } while (choice != 3);
}

int main(void)
{
    displayMenu();
    return 0;
}
