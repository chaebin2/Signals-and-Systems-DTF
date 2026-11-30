import csv
from pathlib import Path
import matplotlib.pyplot as plt

folder = Path(__file__).resolve().parent

for N in [500, 1000, 2000]:

    frequencies = []
    magnitudes = []

    # CSV 파일 읽기
    with open(folder / f"spectrum_{N}.csv", "r", newline="") as file:
        reader = csv.DictReader(file)

        for row in reader:
            frequencies.append(float(row["frequency_hz"]))
            magnitudes.append(float(row["magnitude"]))

    # 그래프 생성
    plt.figure(figsize=(10, 5))
    plt.plot(frequencies, magnitudes)

    plt.title(f"DFT Magnitude Spectrum (N={N})")
    plt.xlabel("Frequency (Hz)")
    plt.ylabel("Magnitude |X[k]|")
    plt.xlim(0, 4000)
    plt.grid(True)

    # 이미지 파일 저장
    plt.savefig(folder / f"spectrum_{N}.png", dpi=300)
    plt.close()

    print(f"N={N} 그래프 저장 완료!")