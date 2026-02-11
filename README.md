# Parallel Binary Tree Hash Calculation using OpenMP

This repository contains a solution for a laboratory assignment on Parallelism and Concurrency. The goal is to securely and efficiently calculate a hash summary of a Binary Search Tree (BST) using a recursive algorithm, parallelized with OpenMP tasks in C.

## Problem

The program generates a binary search tree based on a seed and a number of nodes. It then calculates a composite hash of the entire tree structure and values. This operation is performed both sequentially and in parallel to demonstrate speedup.

The hashing logic combines the hash of the left subtree, the current node's key, and the hash of the right subtree.

## Key Features

*   **Language**: C (Standard Library)
*   **Parallelism**: OpenMP (Task-based parallelism)
*   **Algorithm**: Recursive Divide & Conquer with Cutoff strategy.
    *   Uses `#pragma omp task` to process subtrees in parallel.
    *   Implements a depth-based `cutoff` to switch to sequential execution for lower levels of the tree, minimizing thread creation overhead.
*   **Output**: Resulting Hash (Hexadecimal), Sequential Execution Time, and Parallel Execution Time.

## Building the Project

To compile the program, you need `gcc` (or a compatible compiler) with OpenMP support.
Assuming you have the implementing source files (`bst.c`, `custom_hash.c`) in the same directory:

```bash
gcc -fopenmp -o bst_hash bst_hash.c bst.c custom_hash.c
```

## Running the Program

The program accepts two command-line arguments:
1.  **Seed**: Random seed for tree generation.
2.  **Number of Nodes**: Total nodes in the BST.

Example: runs with seed 10 and 1,000,000 nodes.
```bash
./bst_hash 10 1000000
```
