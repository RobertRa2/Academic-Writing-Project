import csv
import random


def generate_partially_sorted(size, disorder_percentage=0.1):
    data = list(range(size))

    num_swaps = int(size * disorder_percentage)

    for _ in range(num_swaps):
        idx1 = random.randint(0, size - 1)
        idx2 = random.randint(0, size - 1)
        data[idx1], data[idx2] = data[idx2], data[idx1]

    return data


n = 10000  # number of rows
data = generate_partially_sorted(n, 0.1)  # 10% disordered

with open('ListToSortPartialSorted.csv', 'w', newline='') as f:
    writer = csv.writer(f)
    writer.writerow(["Value"])  # header
    for val in data:
        writer.writerow([val])

print(f"Generated {n} partially sorted rows in ListToSort.csv")