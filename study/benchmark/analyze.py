import sys
from pathlib import Path
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

folder = Path(__file__).resolve().parent
source = Path(sys.argv[1]) if len(sys.argv) > 1 else folder / "benchmark_results.csv"
data = np.genfromtxt(source, delimiter=",", names=True)
sizes = np.unique(data["n"])
figure, charts = plt.subplots(1, 2, figsize=(11, 4.7), layout="constrained")
rows = []
for chart, column, label, color in zip(charts, ["shell_ms", "patience_ms"],
        ["Шелла", "Терпеливая"], ["#126a78", "#ae4528"]):
    samples = [data[column][data["n"] == size] for size in sizes]
    means = np.array([group.mean() for group in samples])
    if any(len(group) != 15 for group in samples):
        sys.exit("Необходимо 15 измерений для каждого размера.")

    student_coefficient = 2.144787

    errors = [
    student_coefficient * group.std(ddof=1) / np.sqrt(len(group))
        for group in samples
    ]
    power, intercept = np.polyfit(np.log(sizes), np.log(means), 1)
    factor = np.exp(intercept)
    residual = means - factor * sizes**power
    determination = 1 - sum(residual**2) / sum((means - means.mean())**2)
    deviation = np.sqrt(np.mean(residual**2))
    percentage = np.mean(abs(residual) / means) * 100
    title = "Сортировка Шелла" if column == "shell_ms" else "Терпеливая сортировка"
    rows.append(
        f"## {title}\n\n"
        "Параметры модели T(n) = a · nᵇ<br>\n"
        f"a = {factor:.6e} мс<br>\n"
        f"b = {power:.6f}\n\n"
        "Качество аппроксимации<br>\n"
        f"R² = {determination:.6f}<br>\n"
        f"RMSD = {deviation:.4f} мс<br>\n"
        f"Средняя абсолютная относительная погрешность = {percentage:.2f} %"
    )
    grid = np.linspace(min(sizes), max(sizes), 250)
    chart.plot(grid, factor * grid**power, color=color, label="Модель")
    chart.errorbar(sizes, means, yerr=errors, fmt="o", color="#182e46",
                   capsize=4, markersize=4, label="Среднее и 95% ДИ Стьюдента")
    chart.set_title(label, fontsize=15, color=color)
    chart.set_xlabel("Количество домов")
    chart.set_ylabel("Время сортировки, мс")
    chart.set_ylim(bottom=0)
    chart.grid(alpha=0.2)
    chart.legend(loc="upper left", fontsize=9)
figure.savefig(folder / "sorting_benchmark.png", dpi=160)
readme = folder.parent / "README.md"
results = "\n\n".join(rows)
text = readme.read_text(encoding="utf-8")
start = text.find("## Сортировка Шелла")
end = text.rfind("Средняя абсолютная относительная погрешность")
if start < 0 or end < start:
    sys.exit("В README.md не найден раздел результатов.")
suffix = text[end:].partition("\n")[2]
readme.write_text(text[:start] + results + "\n" + suffix, encoding="utf-8")
print(results)
