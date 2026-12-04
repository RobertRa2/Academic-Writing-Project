# Algorithmic Efficiency vs. Language Performance

An academic project that benchmarks four classic sorting algorithms, implemented in both **C** and **Python**, on a large real-world-style dataset. The goal is to separate two effects that are often mixed together: how much the **choice of algorithm** matters, and how much the **choice of programming language** matters.

The project was developed as a university assignment. The full write-up is available as a paper: [`Sorting_Methods___Paper.pdf`](Sorting_Methods___Paper.pdf).

---

## Table of Contents

- [Overview](#overview)
- [Algorithms Compared](#algorithms-compared)
- [Methodology](#methodology)
- [Repository Contents](#repository-contents)
- [Tech Stack](#tech-stack)
- [Author](#author)

---

## Overview

Sorting is one of the first topics in any algorithms course, and the usual lesson is about asymptotic complexity: `O(n²)` algorithms lose to `O(n log n)` ones as the input grows. In practice, the language and runtime also change the picture dramatically, since compiled C code and interpreted Python code have very different constant factors.

This project puts numbers on both effects by running the same algorithms in both languages on the same data, and discussing where each factor dominates.

---

## Algorithms Compared

| Algorithm | Family | Average complexity |
| --- | --- | --- |
| **Bubble Sort** | Simple, comparison-based | `O(n²)` |
| **Insertion Sort** | Simple, comparison-based | `O(n²)` |
| **Merge Sort** | Divide and conquer | `O(n log n)` |
| **Quick Sort** | Divide and conquer | `O(n log n)` |

---

## Methodology

- Each algorithm is implemented in **C** and in **Python**, following the same logic in both languages.
- All implementations are benchmarked on the same **heterogeneous dataset of one million rows**.
- Execution times are measured and compared across algorithms and across languages.
- The paper also discusses the limitations of the timing approach and the hardware used for the experiments.

---

## Repository Contents

| Path | Description |
| --- | --- |
| `Sorting-In-C/` | C implementations of the sorting algorithms |
| `Sorting-In-PY/` | Python implementations of the sorting algorithms |
| `Sorting_Methods___Paper.pdf` | The academic paper describing the experiments and results |

---

## Tech Stack

| Area | Technologies |
| --- | --- |
| **Languages** | C, Python |
| **Documentation** | LaTeX (paper) |

---

## Author

**Daniel-Robert Rădoi**: [@RobertRa2](https://github.com/RobertRa2)
