# GeneGuard

GeneGuard is a beginner-friendly C++ program that compares two equal-length
DNA sequences and reports the positions where their bases differ.

It is an educational sequence-comparison project. It does **not** determine
whether a difference causes disease or calculate inherited disease risk.

## Requirements

- A C++ compiler that supports C++14 or later

## Build and run

From the repository root:

```sh
g++ -std=c++14 -Wall -Wextra -pedantic project/project.cpp -o geneguard
./geneguard
```

On Windows with MinGW, build with:

```sh
g++ -std=c++14 -Wall -Wextra -pedantic project/project.cpp -o geneguard.exe
geneguard.exe
```

Enter a gene symbol as a label, followed by the reference and sample DNA
sequences. Sequences are case-insensitive; spaces are ignored. Both sequences
must contain only A, C, G, and T and have the same length.

## Example

```text
Gene symbol (label only, e.g. HBB): HBB
Reference DNA sequence: ATGGTG
Sample DNA sequence: ATGTTG

Comparison for HBB:
1 base difference(s) found:
Position 4: G -> T
```

## OOP concepts used

- `DnaSequence` encapsulates and validates a DNA sequence.
- `Mutation` is an abstract base class.
- `SubstitutionMutation` inherits from `Mutation`.
- `MutationAnalyzer` compares two sequences.
- `AnalyzerApplication` handles console input and output.

The program currently reports substitutions in equal-length sequences only.
It does not interpret insertions, deletions, genes, inheritance, or clinical
evidence.
