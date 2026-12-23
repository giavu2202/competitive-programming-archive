# C++ Compile Checker

**English** | [Vietnamese guide](README.vi.md)

Check whether **one file, a folder, or every C++ solution** can compile without opening them one by one in Code::Blocks.

> This tool only **compiles and links** each `.cpp` file independently. It does not run test cases or confirm an Online Judge's Accepted verdict.

## Quick start

1. Open **Git Bash** in your local repository folder (the folder that contains `solutions/` and `tools/`). If you used the usual location:

   ```bash
   cd ~/Projects/competitive-programming-archive
   ```

2. Confirm that GNU G++ is available:

   ```bash
   g++ --version
   command -v g++
   ```

3. Check all solutions:

   ```bash
   bash tools/check-compile.sh all
   ```

**Standard:** `gnu++23` is already the script's default. No extra compiler flag is needed.

## Commands to remember

| Task | Command |
| --- | --- |
| Check all solutions | `bash tools/check-compile.sh all` |
| Check one platform or topic | `bash tools/check-compile.sh dir solutions/cses` |
| Check a smaller topic folder | `bash tools/check-compile.sh dir solutions/cses/dynamic-programming` |
| Check one file | `bash tools/check-compile.sh files solutions/cses/introductory-problems/1094-increasing-array.cpp` |

To check multiple selected files, put their paths after `files`:

```bash
bash tools/check-compile.sh files \
  solutions/cses/introductory-problems/1094-increasing-array.cpp \
  solutions/cses/dynamic-programming/1633-dice-combinations.cpp
```

Replace the example paths with the files or folders you actually want to check. **You never need to edit this README when a new judge or category is added**: `all` and `dir` discover files automatically. Use quotes around paths containing spaces or special characters.

## One-time compiler setup (Windows)

The intended compiler is **GNU G++ (MinGW) bundled with Code::Blocks**, using **GNU++23**. There is no need to install another compiler.

If `g++ --version` fails, in Code::Blocks open **Settings -> Compiler -> Toolchain executables** and find **Compiler's installation directory**. Locate its `bin/g++.exe`.

For an installation in `C:\Program Files\CodeBlocks\MinGW`, enter in Git Bash:

```bash
export PATH="/c/Program Files/CodeBlocks/MinGW/bin:$PATH"
g++ --version
command -v g++
```

This setting lasts for the current terminal session. To make it permanent, add the **same** `export PATH=...` line **once** to `~/.bashrc`, then reopen Git Bash. If Code::Blocks is installed somewhere else, change the path accordingly.

Check that the compiler accepts GNU++23:

```bash
printf 'int main() {}\n' | g++ -std=gnu++23 -x c++ -fsyntax-only -
```

No output and exit code `0` indicate that the flag was accepted. If this fails, inspect `g++ --version` and `command -v g++` before changing the script's standard.

## Reading the output

```text
[CHECK] solutions/.../example.cpp
[OK] solutions/.../example.cpp

Summary: 1 passed, 0 failed, 1 total
```

- **`[OK]`**: compilation and linking succeeded.
- **`[FAIL]`**: G++ reported an error; read the messages immediately above the failure.
- **`Summary`**: the number of successful and failed files.
- Warnings can appear even when compilation succeeds.

The script writes executables only to a temporary folder, cleans them up afterward, and leaves your source files unchanged.

## Troubleshooting

| Symptom | Fix |
| --- | --- |
| `Compiler not found: g++` | Check Code::Blocks' MinGW installation and set `PATH` as above. |
| `No such file or directory` for the script | Open Git Bash at the repository root, then retry. |
| `unrecognized command-line option '-std=gnu++23'` | Check `g++ --version` and `command -v g++`; you may be using a different or old G++. |
| `[FAIL]` for one file | Read the G++ error and rerun only that file using `files`. |
| `No .cpp files to check` | Check the folder or file path you supplied. |

For this archive, the **Online Judge** remains the source of truth for correctness. Use the checker mainly after batch changes or before reviewing the repository.

Script: [`check-compile.sh`](check-compile.sh).
