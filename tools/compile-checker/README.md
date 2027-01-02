# C++ Compile Checker Guide

**[Vietnamese guide](README.vi.md)**

This tool helps you **check whether multiple C++ solutions compile with a single command**. Each `.cpp` file is compiled separately because competitive programming solutions typically have their own `main()` function.

**There is no need to open every file in Code::Blocks or set up GitHub Actions.**

> **Note:** This tool only checks whether each program **compiles and links successfully**. It does not run input/output tests or verify that a solution has received an Accepted verdict on an Online Judge.

## 1. What do you need?

- **Windows + Git Bash** (included with Git for Windows).
- **GNU G++ (MinGW)**, preferably the compiler bundled with **Code::Blocks**.
- A local copy of the repository obtained through Git.

The default C++ standard is **GNU++23** (`-std=gnu++23`). The script already uses this setting, so **you do not need to specify the C++ standard every time you run a check**.

### First-time setup

If you have not cloned the repository yet:

```bash
git clone https://github.com/giavu2202/competitive-programming-archive.git
cd competitive-programming-archive
```

If you have already cloned it, open Git Bash and navigate to the repository folder. For example, if it is stored under `~/Projects`:

```bash
cd ~/Projects/competitive-programming-archive
```

Check the compiler:

```bash
g++ --version
command -v g++
```

If `g++` **cannot be found**, or if you want to use the same compiler as Code::Blocks, open **Code::Blocks → Settings → Compiler → Toolchain executables** to find the compiler installation directory.

For example, if Code::Blocks is installed at `C:\Program Files\CodeBlocks\MinGW`, run the following commands in **Git Bash**:

```bash
export PATH="/c/Program Files/CodeBlocks/MinGW/bin:$PATH"

g++ --version
command -v g++
```

The `export` command only affects the current Git Bash session. Once you have confirmed that it works, you can make the setting permanent by adding the same `export PATH=...` line **once** to `~/.bashrc`, then reopening Git Bash. If Code::Blocks is installed elsewhere, adjust the path accordingly.

## 2. Commands to remember

Open Git Bash **at the repository root** (the folder containing `solutions/` and `tools/`).

| What to check | Command |
| --- | --- |
| **All** `.cpp` files | `bash tools/compile-checker/check-compile.sh all` |
| All **CSES** solutions | `bash tools/compile-checker/check-compile.sh dir solutions/cses` |
| Only the CSES **Dynamic Programming** folder | `bash tools/compile-checker/check-compile.sh dir solutions/cses/dynamic-programming` |
| **One** file | `bash tools/compile-checker/check-compile.sh files "solutions/cses/introductory-problems/1094 - Increasing Array.cpp"` |

To check **multiple selected files**:

```bash
bash tools/compile-checker/check-compile.sh files \
  "solutions/cses/introductory-problems/1094 - Increasing Array.cpp" \
  "solutions/cses/dynamic-programming/1633 - Dice Combinations.cpp"
```

If a filename contains spaces, enclose its entire path in quotes when using `files` mode. For filenames containing `!`, prefer single quotes in Git Bash.

You do not need to update this README whenever you add a new solution or Online Judge platform; the script automatically discovers the files in the selected directory.

## 3. Understanding the results

Example of a successful check:

```text
[CHECK] solutions/cses/introductory-problems/1094 - Increasing Array.cpp
[OK] solutions/cses/introductory-problems/1094 - Increasing Array.cpp

Summary: 1 passed, 0 failed, 1 total
```

- `[OK]`: the file compiled and linked successfully.
- `[FAIL]`: an error occurred; read the G++ messages immediately above it.
- `Summary`: the total numbers of successful and failed files.
- **Warnings** may appear even when a file is counted as successful.

The script **compiles each file independently**, automatically removes temporary executables, and **does not modify your solution files**.

## 4. Common problems

| Problem | How to fix it |
| --- | --- |
| `g++: command not found` or `Compiler not found: g++` | Configure the Code::Blocks MinGW path as explained in Section 1. |
| `tools/compile-checker/check-compile.sh: No such file or directory` | Navigate to the **repository root** and try again. |
| `unrecognized command-line option '-std=gnu++23'` | Check `g++ --version` and `command -v g++`; Git Bash may be using a different or outdated compiler. |
| A `[FAIL]` message appears | Read the compiler error above it, fix the affected file, and run the check again. |
| `No .cpp files to check` | Double-check the directory path or filename you provided. |

## 5. When should you run the checker?

Use `dir` after adding a group of solutions on the same topic; use `all` after making batch changes or before showcasing the repository as part of your portfolio. **You do not have to run the checker after every Accepted submission.**

View the original script: [`check-compile.sh`](check-compile.sh).
