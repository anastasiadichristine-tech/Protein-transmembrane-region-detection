# Protein-transmembrane-region-detection
C program that detects possible transmembrane regions in protein sequences using a hydrophobicity sliding window
# How it works

### Reading the sequence

The program reads a protein sequence (uppercase one-letter code) and prints it, with a symbol under each amino acid showing its category: `*` hydrophobic, `:` intermediate, `.` slightly polar, and a space for polar/charged.

### Hydrophobicity values

The array `h[26]` works as a lookup table  that has one entry for each letter A–Z, holding values on a normalized scale from 0 (most hydrophilic) to 1 (most hydrophobic). Letters that are not amino acids (B, J, O, U, X, Z) are set to 0.

Since uppercase letters have consecutive ASCII codes (A = 65, B = 66, …), the expression `seq[i] - 'A'` gives the letter's index in the array directly (A = 0, B = 1, …, Z = 25).

### Sliding window

For a sequence of length `len` and a window of `w = 20`, there are `count = len - w + 1` windows. For each window starting at position `i`, the program sums the values of residues `i` to `i + w - 1` and stores the average in `avg[i]`.

An outer loop (`i`) moves the window one position at a time, and an inner loop (`j`, from 0 to `w - 1`) adds up the values of the residues inside it, reading `seq[i + j]`.

### Finding the regions

The program finds the window with the highest average. If it is at least 0.65, it prints its start and end positions, then sets that window and every window that overlaps it to `-1`, so the same region is not found again. This repeats until no window above 0.65 is left.

## Compile and run

```bash
gcc Detection_Protein_Transmembrane_Regions.c
./a.out
```

Then type the sequence and press Enter.

You can also read the sequence from a text file (for example `protein.seq`):

```bash
./a.out < protein.seq
```

The file should contain only the sequence in one letter code, in uppercase and on a single line.

## Example output

```
MKTDERNSQLLIVFAVLLIGWAVLFILAKDENRSTGQKDESNRAVLLIVFGIWLAVLIFAMKDERNQ
: .    . *****:****.*:*****:     ...    .  :******.***:****::      

10 - 29 (0.823600)
44 - 63 (0.767600)
```

The first two lines show the sequence and the symbol for each amino acid. Each of the following lines shows a possible transmembrane region: start position, end position, and average hydrophobicity.
