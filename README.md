# 🧠 Linux Fundamentals Notes

This repository contains beginner-friendly notes on key Linux and system programming concepts:

* GCC Compilation Flags
* User Space vs Kernel Space
* Privilege Levels
* `/proc` and `/sys` directories
* Threads Basics

---

## ⚙️ GCC Flags (Compilation Options)

GCC flags control how your C program is compiled.

### 🔹 Common Flags

| Flag              | Meaning                   |
| ----------------- | ------------------------- |
| `-Wall`           | Enable common warnings    |
| `-Wextra`         | Enable extra warnings     |
| `-Werror`         | Treat warnings as errors  |
| `-g`              | Add debugging info        |
| `-O0 / -O2 / -O3` | Optimization levels       |
| `-I`              | Include header directory  |
| `-o`              | Specify output file       |
| `-c`              | Compile only (no linking) |

### 🔹 Example

```bash
gcc -Wall -g main.c -o app
```

---

## 🧠 User Space vs Kernel Space

| Feature      | User Space         | Kernel Space          |
| ------------ | ------------------ | --------------------- |
| Access       | Limited            | Full hardware access  |
| Crash impact | App crash          | System crash          |
| Functions    | `printf`, `malloc` | `printk`, kernel APIs |
| Example      | Applications       | Device drivers        |

👉 User space interacts with kernel via **system calls**

---

## 🔐 Privilege Levels

Modern systems use privilege levels (rings):

| Level  | Description                |
| ------ | -------------------------- |
| Ring 0 | Kernel (highest privilege) |
| Ring 3 | User applications          |

👉 Kernel runs in **Ring 0**
👉 Applications run in **Ring 3**

---

## 📂 Important Directories

---

### 🔹 `/proc` (Process Information)

Virtual filesystem that shows runtime system info.

#### Examples:

```bash
cat /proc/cpuinfo
cat /proc/meminfo
ps aux
```

👉 Contains:

* Process info
* CPU details
* Memory usage

---

### 🔹 `/sys` (Device & Driver Info)

Used to interact with kernel and devices.

```bash
ls /sys/class/
```

👉 Contains:

* Device information
* Driver interfaces
* Kernel objects

---

## 🧵 Threads (Basics)

Threads are lightweight units of execution within a process.

### 🔹 Key Points

* Share same memory space
* Faster than processes
* Used for parallel execution

---

### 🔹 Example (POSIX Threads)

```c
#include <pthread.h>
#include <stdio.h>

void* func(void* arg) {
    printf("Thread running\n");
    return NULL;
}

int main() {
    pthread_t t;
    pthread_create(&t, NULL, func, NULL);
    pthread_join(t, NULL);
    return 0;
}
```

Compile:

```bash
gcc file.c -o app -lpthread
```

---

## 🎯 Summary

* GCC flags control compilation behavior
* User space and kernel space are isolated
* Kernel runs with highest privilege
* `/proc` and `/sys` provide system insights
* Threads enable concurrent execution

---


