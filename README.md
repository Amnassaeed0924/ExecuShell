# ExecuShell
### A Custom Linux Mini Shell Implemented in C

## 📌 Project Overview

ExecuShell is a custom Linux mini shell developed in C as an Operating Systems project.
It mimics basic functionality of a Unix/Linux command interpreter using important
system calls like fork(), execvp(), wait(), chdir(), and dup2().

The shell supports internal commands, external commands, and output redirection.

---

## 🚀 Features

### ✅ Internal Commands
- exit
- cd
- rmdir

### ✅ External Commands
- clear
- echo
- date
- ls
- mkdir
- touch
- rm
- cat
- cp
- mv

### ✅ Additional Functionalities
- Output redirection using:
  echo Hello > file.txt
- Displays current working directory in prompt
- Handles invalid commands
- Supports multiple arguments for commands like ls, cat, cp, and mv

---

## 🛠️ Technologies Used

- Language: C
- Platform: Linux
- System Calls Used:
  - fork()
  - execvp()
  - wait()
  - chdir()
  - dup2()
  - getcwd()

---

## 💻 How to Compile and Run on Linux

### Step 1: Open Terminal
Navigate to your project folder:

cd /path/to/your/project

Example:
cd Desktop/ExecuShell

---

### Step 2: Compile the Program

If your file name is:

customshell2.c

Run:

gcc customshell2.c -o customshell2

If your file name contains spaces like:

customshell 2.c

Use:

gcc "customshell 2.c" -o customshell2

---

### Step 3: Run the Shell

./customshell2

You will see:

Welcome To My Custom Shell
/home/user $

---

## 🧪 Example Commands

ls
mkdir test
cd test
touch file.txt
echo Hello > file.txt
cat file.txt
rm file.txt
cd ..
rmdir test
exit

---

## 🧠 Concepts Implemented

- Process creation and management
- Parent-child process handling
- Command parsing
- File descriptor redirection
- Working directory management
- Basic shell architecture

---

## 📂 Project Structure

ExecuShell/
│
├── customshell2.c
└── README.md

---

## 👩‍💻 Author

Amna Saeed
Operating Systems Project
