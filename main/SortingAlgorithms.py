import csv
import time


def bubble_sort(arr):
    """
    Bubble Sort algorithm.
    Complexity: O(n^2). Suitable for educational purposes or very small datasets.
    """
    n = len(arr)
    arr_copy = arr[:]  # create a copy
    for i in range(n):
        for j in range(0, n - i - 1):
            # compare adjacent elements and swap if they are in the wrong order
            if arr_copy[j] > arr_copy[j + 1]:
                arr_copy[j], arr_copy[j + 1] = arr_copy[j + 1], arr_copy[j]
    return arr_copy


def insertion_sort(arr):
    """
    Insertion Sort algorithm.
    Complexity: O(n^2). Efficient for small datasets or nearly sorted lists.
    """
    arr_copy = arr[:]
    for i in range(1, len(arr_copy)):
        key = arr_copy[i]
        j = i - 1
        # shift elements of arr that are greater than key
        while j >= 0 and key < arr_copy[j]:
            arr_copy[j + 1] = arr_copy[j]
            j -= 1
        arr_copy[j + 1] = key
    return arr_copy


def merge_sort(arr):
    """
    Merge Sort algorithm.
    Complexity: O(n log n). Stable and consistent performance.
    """
    if len(arr) <= 1:
        return arr

    mid = len(arr) // 2
    # recursive calls to split the list into halves
    left = merge_sort(arr[:mid])
    right = merge_sort(arr[mid:])

    return merge(left, right)


def merge(left, right):
    result = []
    i = j = 0
    while i < len(left) and j < len(right):
        if left[i] < right[j]:
            result.append(left[i])
            i += 1
        else:
            result.append(right[j])
            j += 1
    # append remaining elements from either list
    result.extend(left[i:])
    result.extend(right[j:])
    return result


def quick_sort(arr):
    """
    Quick Sort algorithm.
    Complexity: Average O(n log n), Worst O(n^2).
    """
    if len(arr) <= 1:
        return arr
    pivot = arr[len(arr) // 2]
    # partitioning the list into three sub-lists
    return quick_sort([x for x in arr if x < pivot]) + \
        [x for x in arr if x == pivot] + \
        quick_sort([x for x in arr if x > pivot])


def run_comparison(input_csv, output_csv):
    raw_data = []
    headers = []

    with open(input_csv, 'r') as f:
        reader = csv.reader(f)
        headers = next(reader)
        for row in reader:
            if not row:
                continue
            processed_row = []
            for val in row:
                try:
                    # dynamically cast to Float or Integer if possible
                    if '.' in val:
                        processed_row.append(float(val))
                    else:
                        processed_row.append(int(val))
                except ValueError:
                    # fallback to String if numeric conversion fails
                    processed_row.append(val)
            raw_data.append(processed_row)

    # convert rows to columns to sort each data type separately
    columns = list(zip(*raw_data))

    methods = [
        ("Bubble", bubble_sort),
        ("Insertion", insertion_sort),
        ("Merge", merge_sort),
        ("Quick", quick_sort)
    ]

    final_results = {}
    time_row = []
    header_row = []

    for col_idx, col_data in enumerate(columns):
        col_name = headers[col_idx]
        for method_name, func in methods:
            full_name = f"{col_name}_{method_name}"
            header_row.append(full_name)

            start = time.perf_counter()
            sorted_col = func(list(col_data))
            end = time.perf_counter()

            final_results[full_name] = sorted_col
            time_row.append(f"{end - start:.8f}s")

    with open(output_csv, 'w', newline='') as f:
        writer = csv.writer(f)
        writer.writerow(header_row)
        writer.writerow(time_row)

        for row in zip(*final_results.values()):
            writer.writerow(row)

    print(f"Benchmark complete. Performance results saved to: {output_csv}")


if __name__ == "__main__":
    run_comparison('ListToSort.csv', 'SortedList.csv')