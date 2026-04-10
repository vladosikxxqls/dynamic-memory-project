# 📚 Sentence Processor (C / Dynamic Memory)

A sophisticated C application designed for advanced text processing. The program allows users to input sentences, calculate statistical data (average word length), and categorize them based on linguistic complexity.

## 🚀 Key Feature: High-Level Architecture
Unlike standard implementations, this project utilizes a **non-standard approach for function calls**. Instead of using traditional `if-else` or `switch-case` blocks, the system implements a **jump table** (an array of function pointers). This significantly enhances code scalability and mimics advanced architectural patterns found in low-level systems and operating system kernels.

## 🌟 Functional Overview

* **Dual Input Modes**: Support for both interactive keyboard entry and automated file-based input (`data.txt`).
* **Dynamic String Management**: Sentences are stored using dynamic memory allocation (`malloc`, `calloc`, `realloc`), ensuring efficient RAM usage by shrinking allocations to the exact size of the string.
* **Linguistic Analysis**: Implements a custom algorithm to calculate the average word length in a sentence, accounting for punctuation and various whitespace characters.
* **Sentence Filtering**: Automatically segregates "complex" sentences (average word length ≥ 6 characters) into a separate high-priority array.
* **Safe Memory Cleanup**: A dedicated memory management system ensures all dynamically allocated pointers are properly freed, preventing memory leaks.

## 🛠️ Technical Stack

* **Language**: Pure C.
* **Core Concepts**: 
    * **Function Pointers**: Used for the dispatch table in the main menu.
    * **Memory Management**: Precise control over the heap via `malloc`, `realloc`, and `free`.
    * **String Manipulation**: Advanced buffer handling and character-by-character analysis.
    * **File I/O**: Stream-based processing for external data files.

## 📂 Project Structure

- `main.c` — The complete source code including logic for analysis, pointer dispatch, and memory safety.
- `data.txt` — External data source for batch processing.

## 🚀 How to Run

1.  **Compile**:
    ```bash
    gcc main.c -o processor
    ```
2.  **Execute**:
    ```bash
    ./processor
    ```

## 🎮 Logic Example (Jump Table)
```c
// Non-standard dispatch logic instead of switch-case
void (*MenuFuncs[])(char* [], char* [], int*) = { KeyInput, FileInput, CheckFor, Print };
MenuFuncs[choice - 1](sentences, longWordSentences, &n);
