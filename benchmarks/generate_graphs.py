
import os
import pandas as pd
import matplotlib.pyplot as plt

# ==========================================
# FILE PATHS
# ==========================================

BASE_DIR = os.path.dirname(os.path.abspath(__file__))

CSV_FILE = os.path.join(BASE_DIR, "results.csv")

GRAPH_DIR = os.path.join(BASE_DIR, "graphs")

os.makedirs(GRAPH_DIR, exist_ok=True)

# ==========================================
# LOAD BENCHMARK RESULTS
# ==========================================

if not os.path.exists(CSV_FILE):
    raise FileNotFoundError(
        f"Benchmark results not found: {CSV_FILE}"
    )

df = pd.read_csv(CSV_FILE)

if df.empty:
    raise ValueError("Benchmark results CSV is empty.")

required_columns = [
    "DatasetSize",
    "DataStructure",
    "InputOrder",
    "InsertTime_ms",
    "SearchTime_ms",
    "DeleteTime_ms",
    "OperationsTime_ms",
    "Memory_MB"
]

missing = [
    column for column in required_columns
    if column not in df.columns
]

if missing:
    raise ValueError(
        f"Missing CSV columns: {missing}"
    )

print("\nBenchmark data loaded successfully.")

print(df.head())

# Consistent structure order.
structures = [
    "Dynamic Array",
    "Linked List",
    "BST",
    "AVL"
]

df["DataStructure"] = pd.Categorical(
    df["DataStructure"],
    categories=structures,
    ordered=True
)

# ==========================================
# HELPER FUNCTION
# ==========================================

def save_graph(filename):
    path = os.path.join(GRAPH_DIR, filename)

    plt.tight_layout()
    plt.savefig(path, dpi=300, bbox_inches="tight")
    plt.close()

    print(f"Graph saved: {path}")


# ==========================================
# GRAPH 1: INSERTION TIME
# ==========================================

for input_order in ["Sorted", "Shuffled"]:

    subset = df[df["InputOrder"] == input_order]

    plt.figure(figsize=(12, 6))

    for structure in structures:

        data = subset[
            subset["DataStructure"] == structure
        ]

        plt.plot(
            data["DatasetSize"],
            data["InsertTime_ms"],
            marker="o",
            label=structure
        )

    plt.title(
        f"Insertion Time Comparison - {input_order} Input"
    )

    plt.xlabel("Dataset Size")
    plt.ylabel("Insertion Time (ms)")

    plt.legend()
    plt.grid(True, alpha=0.3)

    save_graph(
        f"insertion_time_{input_order.lower()}.png"
    )


# ==========================================
# GRAPH 2: OPERATIONS TIME
# ==========================================

for input_order in ["Sorted", "Shuffled"]:

    subset = df[df["InputOrder"] == input_order]

    plt.figure(figsize=(12, 6))

    for structure in structures:

        data = subset[
            subset["DataStructure"] == structure
        ]

        plt.plot(
            data["DatasetSize"],
            data["OperationsTime_ms"],
            marker="o",
            label=structure
        )

    plt.title(
        f"Search and Deletion Time - {input_order} Input"
    )

    plt.xlabel("Dataset Size")
    plt.ylabel("Operations Time (ms)")

    plt.legend()
    plt.grid(True, alpha=0.3)

    save_graph(
        f"operations_time_{input_order.lower()}.png"
    )


# ==========================================
# GRAPH 3: MEMORY USAGE
# ==========================================

for input_order in ["Sorted", "Shuffled"]:

    subset = df[df["InputOrder"] == input_order]

    plt.figure(figsize=(12, 6))

    for structure in structures:

        data = subset[
            subset["DataStructure"] == structure
        ]

        plt.plot(
            data["DatasetSize"],
            data["Memory_MB"],
            marker="o",
            label=structure
        )

    plt.title(
        f"Estimated Memory Usage - {input_order} Input"
    )

    plt.xlabel("Dataset Size")
    plt.ylabel("Estimated Memory (MB)")

    plt.legend()
    plt.grid(True, alpha=0.3)

    save_graph(
        f"memory_usage_{input_order.lower()}.png"
    )


# ==========================================
# GRAPH 4: SORTED VS SHUFFLED
# ==========================================

largest_size = df["DatasetSize"].max()

comparison = df[
    df["DatasetSize"] == largest_size
]

pivot = comparison.pivot(
    index="DataStructure",
    columns="InputOrder",
    values="InsertTime_ms"
)

pivot = pivot.reindex(structures)

pivot.plot(
    kind="bar",
    figsize=(12, 6)
)

plt.title(
    f"Sorted vs Shuffled Insertion Time ({largest_size} Records)"
)

plt.xlabel("Data Structure")
plt.ylabel("Insertion Time (ms)")

plt.xticks(rotation=0)
plt.grid(axis="y", alpha=0.3)
plt.legend(title="Input Order")

save_graph("sorted_vs_shuffled.png")


# ==========================================
# COMPLETION
# ==========================================

print("\n======================================")
print("       GRAPH GENERATION COMPLETE")
print("======================================")

print(f"All graphs saved inside:\n{GRAPH_DIR}")
