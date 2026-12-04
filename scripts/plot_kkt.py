import argparse
import re
import subprocess
from dataclasses import dataclass
from pathlib import Path

from matplotlib.figure import Figure


CASE_ROW = re.compile(
    r"^([A-D]) +a = (\S+) +x\* = \(([^,\n]+), ([^)\n]+)\)"
    r" +f\(x\*\) = (\S+).*$",
    re.MULTILINE,
)
DEFAULT_OUTPUT = Path(__file__).resolve().parents[1] / "graph" / "kkt_control.png"


@dataclass(frozen=True)
class Optimum:
    label: str
    a: float
    x1: float
    x2: float
    value: float


def read_control_example(executable: Path):
    result = subprocess.run(
        [str(executable.resolve())],
        capture_output=True,
        encoding="utf-8",
    )
    if result.returncode:
        raise SystemExit(result.stdout + result.stderr)

    rows = list(CASE_ROW.finditer(result.stdout))
    if [row[1] for row in rows] != list("ABCD"):
        raise SystemExit("В выводе контрольного примера ККТ ожидались четыре строки A, B, C и D.")

    optima = []
    for row in rows:
        label, a, x1, x2, value = row.groups()
        optima.append(Optimum(label, float(a), float(x1), float(x2), float(value)))

    start = result.stdout.rfind("Контрольный пример ККТ", 0, rows[0].start())
    if start == -1:
        start = rows[0].start()
    return optima, result.stdout[start:rows[-1].end()]


def plot_control_example(optima, output: Path):
    figure = Figure(figsize=(8, 5), constrained_layout=True)
    axes = figure.subplots()
    axes.set_title("Контрольный пример ККТ", loc="left", fontsize=17, pad=12)
    axes.set(
        xlabel=r"$x_1$",
        ylabel=r"$x_2$",
        xlim=(-0.12, 2.2),
        ylim=(-0.12, 2.2),
        xticks=(0, 0.5, 1, 1.5, 2),
        yticks=(0, 0.5, 1, 1.5, 2),
        aspect="equal",
    )
    axes.set_axisbelow(True)
    axes.grid(color="#e1e7eb", linewidth=0.8)
    axes.spines["top"].set_visible(False)
    axes.spines["right"].set_visible(False)
    axes.fill(
        (0, 2, 0), (0, 0, 2),
        facecolor="#e7f0f7", edgecolor="#37586e", linewidth=1.6,
        label="Допустимая область",
    )
    axes.text(1.0, 1.08, r"$x_1+x_2=2$", rotation=-45, color="#37586e")

    colors = ("#1e6e8c", "#527234", "#ac5328", "#894474")
    for point, color in zip(optima, colors):
        axes.scatter(
            point.x1, point.x2, s=90, color=color, edgecolors="white", linewidths=1.2,
            zorder=3,
            label=rf"$\mathrm{{{point.label}}}\quad a={point.a:g},\ f(x^*)={point.value:g}$",
        )
        axes.annotate(
            point.label, (point.x1, point.x2), xytext=(7, 7),
            textcoords="offset points", color=color, weight="bold",
        )

    axes.legend(loc="upper left", bbox_to_anchor=(1.03, 1), frameon=False, labelspacing=0.9)
    output.parent.mkdir(parents=True, exist_ok=True)
    figure.savefig(output, dpi=180)


def main():
    parser = argparse.ArgumentParser(description="График по выводу контрольного примера ККТ.")
    parser.add_argument("executable", type=Path, help="Путь к собранному kkt_example")
    parser.add_argument("--output", type=Path, default=DEFAULT_OUTPUT)
    args = parser.parse_args()

    optima, report = read_control_example(args.executable)
    plot_control_example(optima, args.output)
    print(report)
    print(f"График сохранён в {args.output}")


if __name__ == "__main__":
    main()
