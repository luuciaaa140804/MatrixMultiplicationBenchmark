from matrix_mult import create_matrices, multiply_matrices
from time import perf_counter
import os

# Sizes
matrix_sizes = [128, 256, 512]
num_runs = 5  # repetitions

# Folder to keep the results
os.makedirs('../../results', exist_ok=True)
results_file = '../../results/python_times.csv'

results = []

for n in matrix_sizes:
    A, B = create_matrices(n)
    times = []
    for _ in range(num_runs):
        start = perf_counter()
        multiply_matrices(A, B)
        times.append(perf_counter() - start)
    avg_time = sum(times)/num_runs
    results.append((n, avg_time))

# Keep the results in CSV
with open(results_file, 'w') as f:
    f.write("size,avg_time\n")
    for n, t in results:
        f.write(f"{n},{t}\n")

print(f"Results are kept in {results_file}")
