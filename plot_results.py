import csv
import matplotlib.pyplot as plt

with open('benchmark_results.csv', newline='') as file:
    rows = list(csv.DictReader(file))

structures = list(dict.fromkeys(row['Structure'] for row in rows))
metrics = [
    ('Insertion_ms', 'Insertion Time (ms)', 'insertion_time.png'),
    ('Search_1000_ms', 'Time for 1,000 Searches (ms)', 'search_time.png'),
    ('Mixed_10000_ops_ms', 'Time for 10,000 Mixed Operations (ms)', 'mixed_operations_time.png'),
    ('Estimated_Memory_Bytes', 'Estimated Data-Structure Memory (bytes)', 'estimated_memory.png')
]

for field, ylabel, filename in metrics:
    plt.figure()
    for structure in structures:
        selected = [row for row in rows if row['Structure'] == structure]
        x = [int(row['Records']) for row in selected]
        y = [float(row[field]) for row in selected]
        plt.plot(x, y, marker='o', label=structure)
    plt.xlabel('Number of Booking Records')
    plt.ylabel(ylabel)
    plt.title(ylabel + ' vs Dataset Size')
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    plt.savefig(filename)
    plt.close()

print('Created 4 graphs from benchmark_results.csv')
