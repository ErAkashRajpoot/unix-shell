# Custom Unix Shell (C)

A minimal Unix-like shell implemented in **C** as a systems programming project.  
It supports command execution, built-ins (`cd`, `exit`), background jobs (`&`), and Ctrl+C handling —  
demonstrating **process control, job scheduling, and Unix system calls**.

---

## 🚀 Features
- Execute external commands using `fork`, `execvp`, and `waitpid`
- Built-in commands: `cd`, `exit`
- Background job execution with `&`
- Proper signal handling: foreground jobs terminate on **Ctrl+C**, shell continues
- Terminal control using **process groups** (`setpgid`, `tcsetpgrp`)

### Demo Screenshot
![shell Demo](docs/screenshot.png)

---

## 🛠️ Build Instructions
Clone the repo and build with `make`:

```bash
git clone https://github.com/ErAkashRajpoot/unix-shell.git
cd unix-shell
make
./shell 
