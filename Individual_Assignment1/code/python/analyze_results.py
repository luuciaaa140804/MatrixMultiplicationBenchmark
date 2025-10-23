import pandas as pd
import matplotlib.pyplot as plt
import os

# Define file paths
base_path = "../../results"
files = {
    "Python": os.path.join(base_path, "python_times.csv"),
    "Java": os.path.join(base_path, "java_times.csv"),
    "C++": os.path.join(base_path, "cpp_times.csv"),
}

data = []

# Read and prepare each result file
for lang, path in files.items():
    df = pd.read_csv(path)
    df["language"] = lang
    # Rename column for plotting
    df = df.rename(columns={"avg_time": "mean"})
    # Add dummy std column (0)
    df["std"] = 0
    data.append(df)

# Combine all results
summary_df = pd.concat(data)
summary_df.to_csv(os.path.join(base_path, "results_summary.csv"), index=False)

# Plot the results
plt.figure(figsize=(8, 5))
for lang in summary_df["language"].unique():
    subset = summary_df[summary_df["language"] == lang]
    plt.errorbar(
        subset["size"], subset["mean"], yerr=subset["std"],
        label=lang, capsize=5, marker="o"
    )

plt.xlabel("Matrix size (n x n)")
plt.ylabel("Execution time (seconds)")
plt.title("Matrix Multiplication Performance Comparison")
plt.legend()
plt.grid(True)
plt.tight_layout()

# Save the plot
plt.savefig(os.path.join(base_path, "benchmark_comparison.png"), dpi=300)
plt.show()

print("✅ Analysis complete.")
print("Results saved in results/results_summary.csv and benchmark_comparison.png")
