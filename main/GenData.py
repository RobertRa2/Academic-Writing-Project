import csv
import random
import string


def generate_massive_csv(filename, num_rows=100000):
    with open(filename, 'w', newline='') as f:
        writer = csv.writer(f)
        writer.writerow(["Integers", "Floats", "Strings", "Chars"])

        for _ in range(num_rows):
            row = [
                random.randint(-1000000, 1000000),
                round(random.uniform(0.0, 1000.0), 4),
                ''.join(random.choices(string.ascii_letters, k=8)),
                random.choice(string.ascii_uppercase)
            ]
            writer.writerow(row)

    print(f"Fișierul '{filename}' a fost generat cu {num_rows} rânduri.")


generate_massive_csv('ListToSort.csv', 100000)