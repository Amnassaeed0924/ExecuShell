#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h> // Needed for open, O_WRONLY, O_CREAT (for redirection)

/*Commands used in this program are: 
1. exit | 2. clear | 3. echo | 4. date | 5. ls | 6. mkdir | 7. rmdir | 8. cd 
9. touch | 10. rm | 11. cat | 12. cp | 13. mv | (and output redirection: echo > file) */

// Utility function to extract the first argument after a command
char* get_arg_from_input(char *input, int command_len) {
    char *arg = input + command_len;
    // Skip leading spaces
    while (*arg == ' ') {
        arg++;
    }
    
    // Check if there is an argument
    if (strlen(arg) == 0) {
        return NULL;
    }

    // Find the end of the first argument and null-terminate it.
    char *end = arg;
    while (*end != ' ' && *end != '\0') {
        end++;
    }
    // Only null-terminate if a space was found
    if (*end == ' ') {
        *end = '\0'; // Null-terminate the argument where the space was
    }

    return arg;
}

// UTILITY FUNCTION: parse_input (Checks for output redirection)
int parse_input(char *input, char *command_part, char *file_part) {
    char *redirection_char = strchr(input, '>');

    if (redirection_char == NULL) {
        // If no redirection, command_part is the full input
        strcpy(command_part, input);
        file_part[0] = '\0';
        return 0; // No redirection
    }

    // 1. Separate the command part
    size_t cmd_len = redirection_char - input;
    strncpy(command_part, input, cmd_len);
    command_part[cmd_len] = '\0';

    // 2. Separate the file part (and trim spaces)
    char *file_start = redirection_char + 1;
    while (*file_start == ' ') {
        file_start++;
    }
    char *file_end = file_start + strlen(file_start) - 1;
    while (file_end > file_start && *file_end == ' ') {
        file_end--;
    }
    *(file_end + 1) = '\0';

    strcpy(file_part, file_start);

    return 1; // Redirection found
}


void executecommands(char input[100], const char *output_file)
{
    // A. Internal Commands (No fork/execvp needed)
    if (strcmp(input, "exit") == 0)
    {
        exit(0);
    }

    // --- Command: rmdir (Internal execution using rmdir() system call) ---
    if (strncmp(input, "rmdir", 5) == 0)
    {
        char *dir_name = input + 5;
        while (*dir_name == ' ') dir_name++;
        
        if (rmdir(dir_name) == -1)
        {
            perror("rmdir failed");
        }
        else
        {
            printf("Directory '%s' removed successfully.\n", dir_name);
        }
        return; // Handled internally
    }
    
    // B. External Commands (Use fork/execvp)
    
    // --- Command: clear ---
    else if (strcmp(input, "clear") == 0)
    {
        // ...
    }

    // --- Command: ls (Handles arguments with strtok) ---
    else if (strncmp(input, "ls", 2) == 0)
    {
        // ...
    }
    
    // --- Command: date (No arguments) ---
    else if (strcmp(input, "date") == 0)
    {
        // ...
    }

    // --- Command: mkdir (Single argument) ---
    else if (strncmp(input, "mkdir", 5) == 0)
    {
        // ...
    }

    // --- Command: touch (Single argument) ---
    else if (strncmp(input, "touch", 5) == 0)
    {
        // ...
    }

    // --- Command: rm (Single argument) ---
    else if (strncmp(input, "rm", 2) == 0)
    {
        // ...
    }
    
    // --- Command: cat (Handles arguments with strtok) ---
    else if (strncmp(input, "cat", 3) == 0)
    {
        // ...
    }
    
    // NEW COMMAND: cp (Copy)
    else if (strncmp(input, "cp", 2) == 0)
    {
        // ...
    }

    // NEW COMMAND: mv (Rename/Move)
    else if (strncmp(input, "mv", 2) == 0)
    {
        // ...
    }

    // --- Command: echo (With or without redirection) ---
    else if (strncmp(input, "echo", 4) == 0)
    {
        // ...
    }
    
    else {
        // Command not found if none of the if/else if blocks matched
        printf("CustomShell: Command not found: %s\n", input);
        return;
    }


// -----------------------------------------------------------------
// --- EXECUTION BLOCK (fork and execvp) ---
// -----------------------------------------------------------------
    
    // --- Fork/Exec Logic for all external commands ---
    pid_t pid = fork();
    if (pid == -1)
    {
        perror("fork failed");
    }
    else if (pid == 0) // Child Process
    {
        // LOGIC FOR OUTPUT REDIRECTION (echo > file)
        if (output_file[0] != '\0')
        {
            // Open file for Write Only, Create if it doesn't exist, and Truncate (overwrite)
            int fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0)
            {
                perror("open failed for redirection");
                exit(1);
            }
            // Redirect STDOUT (file descriptor 1) to the file descriptor (fd)
            if (dup2(fd, STDOUT_FILENO) == -1) {
                perror("dup2 failed");
                exit(1);
            }
            close(fd); // Close the original file descriptor
        }

        // --- CLEAR ---
        if (strcmp(input, "clear") == 0) {
             char *args[] = {"clear", NULL};
             execvp(args[0], args);
        }
        // --- DATE ---
        else if (strcmp(input, "date") == 0) {
             char *args[] = {"date", NULL};
             execvp(args[0], args);
        }
        // --- ECHO ---
        else if (strncmp(input, "echo", 4) == 0) {
             char *echo_arg = input + 4;
             while (*echo_arg == ' ') echo_arg++;
             char *args[] = {"echo", echo_arg, NULL};
             execvp("echo", args);
        }
        // --- MKDIR / TOUCH / RM (commands with single file arguments) ---
        else if (strncmp(input, "mkdir", 5) == 0) {
            char *dir_name = get_arg_from_input(input, 5);
            if (dir_name != NULL) {
                char *args[] = {"mkdir", dir_name, NULL};
                execvp(args[0], args);
            }
        }
        else if (strncmp(input, "touch", 5) == 0) {
            char *file_name = get_arg_from_input(input, 5);
            if (file_name != NULL) {
                char *args[] = {"touch", file_name, NULL};
                execvp(args[0], args);
            }
        }
        else if (strncmp(input, "rm", 2) == 0) {
            char *file_name = get_arg_from_input(input, 2);
            if (file_name != NULL) {
                char *args[] = {"rm", file_name, NULL};
                execvp(args[0], args);
            }
        }
        
        // --- LS / CAT / CP / MV (commands that use strtok for multiple arguments) ---
        else if (strncmp(input, "ls", 2) == 0 || strncmp(input, "cat", 3) == 0 ||
                 strncmp(input, "cp", 2) == 0 || strncmp(input, "mv", 2) == 0) 
        {
            char *args[100];
            const char *cmd;
            int offset;
            
            // Determine command and offset
            if (strncmp(input, "ls", 2) == 0) { cmd = "ls"; offset = 2; }
            else if (strncmp(input, "cat", 3) == 0) { cmd = "cat"; offset = 3; }
            else if (strncmp(input, "cp", 2) == 0) { cmd = "cp"; offset = 2; }
            else if (strncmp(input, "mv", 2) == 0) { cmd = "mv"; offset = 2; }
            else { exit(1); } // Should not happen

            args[0] = (char*)cmd;
            int i = 1;
            
            // Use a local copy of input to safely use strtok
            char input_copy[100];
            strcpy(input_copy, input); 
            
            // Start tokenizing from the character after the command
            char *token = strtok(input_copy + offset, " ");
            
            // Populate args array using pointers into the stable input_copy buffer
            while (token != NULL && i < 99) {
                // Ignore empty tokens caused by multiple spaces
                if (strlen(token) > 0) {
                    args[i++] = token;
                }
                token = strtok(NULL, " ");
            }
            args[i] = NULL;
            execvp(args[0], args);
        }
        
        // --- END OF EXECVP COMMANDS ---
        
        perror("execvp failed");
        exit(1);
    }
    else // Parent Process
    {
        wait(NULL);
    }
}

void handle_cd_command(char *path)
{
    // Handles 'cd' (with no path) or 'cd /some/path'
    if (path == NULL || strlen(path) == 0)
    {
        char *home_dir = getenv("HOME");
        if (home_dir == NULL)
        {
            perror("Failed to get home directory");
            return;
        }
        if (chdir(home_dir) == -1)
        {
            perror("chdir to home failed");
            return;
        }
    }
    else
    {
        if (chdir(path) == -1)
        {
            // Error message similar to bash
            fprintf(stderr, "CustomShell: cd: %s: No such file or directory\n", path);
            return;
        }
    }
}

void currentworkingdirectory()
{
    // Prints the current working directory for the prompt
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != NULL)
    {
        printf("%s", cwd); // Print CWD without newline
    }
    else
    {
        perror("getcwd failed");
    }
}

int main()
{
    char input_full[100];
    char command_part[100];
    char file_part[100]; // Stores the filename for output redirection (if present)
    char *cd_arg = NULL;
    char input_copy[100]; // Buffer for strtok to safely modify input

    printf("\t\t\t\tWelcome To My Custom Shell\n");

    while (1)
    {
        currentworkingdirectory();

        printf(" $ "); // Prompt
        
        if (fgets(input_full, sizeof(input_full), stdin) == NULL) {
            // Handle Ctrl+D (EOF)
            printf("\nexit\n");
            exit(0);
        }
        
        // Remove trailing newline
        input_full[strcspn(input_full, "\n")] = '\0';
        
        // LOGIC FOR REDIRECTION PARSING
        // Check for output redirection and split the command and file parts
        parse_input(input_full, command_part, file_part);

        // --- Handle CD command (must be internal) ---
        strcpy(input_copy, command_part); 
        char *token = strtok(input_copy, " ");
        
        if (token != NULL && strcmp(token, "cd") == 0)
        {
            // Get the argument (the path) after "cd"
            cd_arg = strtok(NULL, " ");
            handle_cd_command(cd_arg);
        }
        // --- Execute other commands ---
        else if (command_part[0] != '\0')
        {
            // Pass the command and the redirection file name to the executor
            executecommands(command_part, file_part);
        }
    }

    return 0;
}
