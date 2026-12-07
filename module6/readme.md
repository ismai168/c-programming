# Module 6: Modifying Coreutils Commands

## 1. Problem Statement
The objective of this assignment is to modify two GNU Coreutils utilities (`ls` and `whoami`) to change their default behaviors:
- **`ls`:** Modify the source code so that the default execution outputs file information in the long format (`-l`), equivalent to running `ls -l`.
- **`whoami`:** Modify the source code so that the command outputs the prefix string "You are: " followed by the current user's username.

## 2. Describe the Solution
- **`ls.c`:** Updated the default format state variable within the initialization logic of `src/ls.c` to enforce `long_format` by default, bypassing the standard terminal-detection check.
- **`whoami.c`:** Replaced the standard `puts (pw->pw_name);` call in `src/whoami.c` with a formatted `printf ("You are: %s\n", pw->pw_name);` statement to include the required prefix string.

## 3. Pros and Cons of Your Solution
- **Pros:**
  - Extremely lightweight code modifications with negligible impact on execution performance.
  - Accurately meets all assignment formatting and output requirements.
- **Cons:**
  - Hardcoding default output behaviors can break shell scripts or automated tools that rely on traditional POSIX output formats for these utilities.
