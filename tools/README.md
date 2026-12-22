# C++ Compile Checker

A lightweight Bash utility for checking C++ solutions in this repository.

The tool supports checking all solutions, a specific directory, or selected source files.

> This tool checks compilation only. It does not verify problem correctness or Online Judge verdicts.

## 1. Compiler Configuration

This repository uses the MinGW GCC compiler bundled with Code::Blocks.

Open Git Bash and configure the compiler:

```
export CXX="/c/Program Files/CodeBlocks/MinGW/bin/g++.exe"
```

Verify the compiler:

```
"$CXX" --version
```

Default C++ standard: `GNU++17`.

## 2. Usage

Run commands from the repository root.

### Check all solutions

```
bash tools/check-compile.sh all
```

### Check a specific platform

```
bash tools/check-compile.sh dir solutions/cses
```

### Check a specific topic

```
bash tools/check-compile.sh dir solutions/cses/dynamic-programming
```

### Check selected files

```
bash tools/check-compile.sh files \
  solutions/cses/introductory-problems/1094-increasing-array.cpp \
  solutions/codeforces/4C-registration-system.cpp
```

## 3. Change C++ Standard

The default standard is GNU++17.

To check using GNU++23:

```
CXXSTD=gnu++23 bash tools/check-compile.sh all
```

Make sure the installed GCC version supports the selected standard.

## 4. Understanding Results

- `[OK]`: The source file compiled successfully.
    
- `[FAIL]`: Compilation or linking failed.
    
- `Passed`: Number of successfully compiled files.
    
- `Failed`: Number of files with compilation errors.
    

Compiler warnings may still appear even when a file is successfully compiled.

## 5. Recommended Usage

|Situation|Recommended command|
|---|---|
|After adding several solutions|`bash tools/check-compile.sh all`|
|After updating CSES solutions|`bash tools/check-compile.sh dir solutions/cses`|
|After changing a specific solution|`bash tools/check-compile.sh files <file.cpp>`|
|Before reviewing the archive|`bash tools/check-compile.sh all`|

## 6. Important Notes

- Each `.cpp` file is compiled independently.
    
- Temporary executables are automatically removed.
    
- Existing solution files are not modified.
    
- A successful compilation does not guarantee an Accepted verdict.
    
- Always verify problem correctness through the corresponding Online Judge.