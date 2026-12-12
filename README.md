# JugarOS — Part 1: Kernel Build & Custom System Calls (Group 7)

- **Course:** OS Lab Final Semester Project (45 Marks)
- **Instructor:** Ma'am Mustafshira Fatima
- **OS Name:** `JugarOS`
- **Kernel Version:** `6.12.121-G7-jugaros`
- **Author (Part 1):** Roll No. `242816`
- **Group 7 Roll Nos:** `242816`, `242789`, `242768`, `242714`

## What Part 1 Implements
1. **Custom Kernel Version & Small Config:** Built Linux `6.12.121` using `make localmodconfig` with `CONFIG_DEBUG_INFO_NONE=y` and `EXTRAVERSION = -G7-jugaros`.
2. **Boot Banner (`init/main.c`):** Prints `JugarOS - Group 7 - Roll Nos: 242816, 242789, 242768, 242714` right after `linux_banner`.
3. **Three Custom System Calls (`kernel/g7_syscalls.c`):**
   - `463` (`g7_procinfo`): Copies calling process `pid`, `ppid`, `uid`, `gid`, `comm[16]`, `nice` to user space (`-EFAULT` on `NULL`/bad pointer).
   - `464` (`g7_info`): Copies Group 7 parameters (`group=7`, `time_slice_ms=200`, `mem_threshold_mb=80`, `dev_buffer_kb=4`, `os_name="JugarOS"`) to user space (`-EFAULT` on `NULL`/bad pointer).
   - `465` (`g7_procinfo_pid`, bonus): Takes a `pid` and returns that process's info (`-EINVAL` if `pid <= 0`, `-ESRCH` if not found, `-EFAULT` on `NULL`/bad pointer).
4. **User-Space Test (`g7_test.c`):** Exercises `463`, `464`, and `465` (including `PID 1`, `PID 0`, `PID 999999`, and `NULL` pointers) via `syscall()`.

## Build & Verify
```bash
gcc -Wall -Wextra -o g7_test g7_test.c
uname -r
sudo dmesg | grep JugarOS
./g7_test
```
See `test_log.txt` for real verification outputs and `BUILDLOG.md` for full step-by-step logs and AI-use declaration.

## Verification Screenshot (`uname -r`, Boot Banner & `./g7_test`)
![JugarOS Part 1 Verification](screenshots/part1_verification.png)
