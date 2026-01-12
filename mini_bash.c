#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 100

int main()
{
    char input_buffer[MAX_CMD_LEN]; // ה-Buffer היחיד שלנו (Zero Copy)
    char *args[MAX_ARGS];           // מערך מצביעים למילים
    char *token;
    char command_path[MAX_CMD_LEN];

    while (1)
    {
        printf("mini_bash> ");
        if (fgets(input_buffer, sizeof(input_buffer), stdin) == NULL)
        {
            break; // יציאה בלחיצת Ctrl+D
        }

        // הסרת תו ה-Newline
        input_buffer[strcspn(input_buffer, "\n")] = 0;

        // פיצול הקלט למילים
        int arg_count = 0;
        token = strtok(input_buffer, " ,\t");
        while (token != NULL && arg_count < MAX_ARGS - 1)
        {
            args[arg_count] = token;
            token = strtok(NULL, " ,\t");
            arg_count++;
        }
        args[arg_count] = NULL; // סיום מערך המילים

        if (args[0] == NULL)
        {
            continue;
        }
        if (strcmp(args[0], "exit") == 0)
        {
            exit(0); // יציאה מפקודת exit
        }
        else if (strcmp(args[0], "cd") == 0)
        {
            if (args[1] == NULL)
            {
                fprintf(stderr, "cd: missing argument\n");
            }
            else
            {
                if (chdir(args[1]) != 0)
                {
                    perror("cd failed");
                }
            }
        }
        else
        {
            int found = 0; // דגל לסימון האם הקובץ נמצא

            // שלב א': חיפוש בתיקיית הבית (HOME) [cite: 30]
            char *home_dir = getenv("HOME");
            if (home_dir != NULL)
            {
                // בניית הנתיב: HOME/command
                snprintf(command_path, MAX_CMD_LEN, "%s/%s", home_dir, args[0]);
                // בדיקה האם הקובץ קיים וניתן להרצה (X_OK) [cite: 34]
                if (access(command_path, X_OK) == 0)
                {
                    found = 1;
                }
            }

            // שלב ב': חיפוש בתיקיית /bin (אם לא נמצא בבית) [cite: 35]
            if (!found)
            {
                snprintf(command_path, MAX_CMD_LEN, "/bin/%s", args[0]);
                if (access(command_path, X_OK) == 0)
                {
                    found = 1;
                }
            }

            // שלב ג': טיפול בשגיאה אם לא נמצא [cite: 38]
            if (!found)
            {
                printf("[%s]: Unknown Command\n", args[0]); // פורמט שנדרש בהנחיות [cite: 39]
            }
            else
            {
                // שלב ד': הרצת הפקודה שנמצאה באמצעות fork/exec [cite: 41]
                pid_t pid = fork(); // יצירת תהליך בן [cite: 42]

                if (pid < 0)
                {
                    perror("fork failed");
                }
                else if (pid == 0)
                {
                    // *** קוד תהליך הבן (Child) ***
                    // החלפת התוכנית בזיכרון לקובץ שמצאנו
                    execv(command_path, args); // [cite: 43]

                    // אם הגענו לפה, execv נכשל
                    perror("execv failed"); // [cite: 46]
                    exit(1);                // סיום תהליך הבן עם שגיאה
                }
                else
                {
                    // *** קוד תהליך האב (Parent) ***
                    int status;
                    wait(&status); // המתנה לסיום הבן [cite: 44]

                    // בדיקה אם הבן סיים בצורה נורמלית והדפסת הפלט הנדרש
                    if (WIFEXITED(status))
                    {
                        printf("Command executed successfully, exit code: %d\n", WEXITSTATUS(status)); // [cite: 45]
                    }
                }
            }
        }
    }
    return 0;
}
