# Comparative Analysis of Sorting Algorithms (Quicksort vs Introsort)

This repository contains the coursework materials for the "Algorithms and Data Structures" course.

## Project Overview

This project focuses on the theoretical and experimental comparison of two sorting algorithms:
- **Quicksort**
- **Introsort** 

## Repository Contents

- `quicksort_vs_introsort.cpp` — C++ source code containing the implementation of both algorithms, test data generators, and execution time measurements.
- `sort_comparison.csv` — Spreadsheet with experimental data and results (CSV format; opens in Excel/LibreOffice).
- `quicksort_vs_introsort.docx` — Full coursework report including theory, graphs, and conclusions.
- `presentation.pdf` — Defense presentation slides (up to 10 slides).
- `README.md` — This file.

### Key Result

On an array of **1000 elements** in ascending order, IntroSort is almost **13 times faster** than QuickSort (0.5289 ms vs. 6.7940 ms). This empirically confirms the theoretical difference in complexity: QuickSort degrades to O(n²), while IntroSort preserves O(n log n) by switching to Heapsort.


**Author:** Vladimir Nazarov
