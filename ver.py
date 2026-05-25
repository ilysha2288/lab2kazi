import numpy as np
import glob
import pandas as pd


def read_matrix(filename):
    """
    Чтение квадратной матрицы из файла
    """

    with open(filename) as f:
        data = [float(x) for line in f for x in line.split()]

    n = int(len(data) ** 0.5)

    return np.array(data).reshape(n, n)


# Получение всех файлов результатов
result_files = glob.glob("C_*_T*.txt")

# Сортировка
result_files.sort(
    key=lambda f: (
        int(f.split('_')[1]),
        int(f.split('T')[1].split('.')[0])
    )
)

if not result_files:
    print("Файлы результатов не найдены.")
else:
    rows = []

    for c_file in result_files:

        # Извлечение N и числа потоков
        N = int(c_file.split('_')[1])

        threads = int(
            c_file.split('T')[1].split('.')[0]
        )

        print("\n====================================")
        print(f"N = {N}, Threads = {threads}")
        print("====================================")

        # Чтение матриц
        A = read_matrix(f"A_{N}.txt")
        B = read_matrix(f"B_{N}.txt")
        C_prog = read_matrix(c_file)

        # Эталонный результат
        C_ref = np.dot(
            A.astype(np.float64),
            B.astype(np.float64)
        ).astype(np.float32)

        # Ошибки
        abs_diff = np.abs(C_ref - C_prog)

        max_abs = np.max(abs_diff)

        mean_abs = np.mean(abs_diff)

        rel_diff = abs_diff / (np.abs(C_ref) + 1e-10)

        max_rel = np.max(rel_diff)

        idx = np.unravel_index(
            np.argmax(abs_diff),
            abs_diff.shape
        )

        print(f"Макс. абсолютная ошибка : {max_abs:.2e}")
        print(f"Средняя ошибка          : {mean_abs:.2e}")
        print(f"Макс. относительная     : {max_rel:.2e}")

        print(f"Позиция ошибки          : {idx}")

        print(f"C_prog[{idx}] = {C_prog[idx]:.10f}")
        print(f"C_ref [{idx}] = {C_ref[idx]:.10f}")

        # Проверка
        rtol = 1e-4
        atol = 1.0

        passed = np.allclose(
            C_ref,
            C_prog,
            rtol=rtol,
            atol=atol
        )

        if passed:
            print("ВЕРИФИКАЦИЯ ПРОЙДЕНА")
            status = "✅"
        else:
            print("ВЕРИФИКАЦИЯ НЕ ПРОЙДЕНА")
            status = "❌"

        rows.append({
            "N": N,
            "Threads": threads,
            "max_abs_error": max_abs,
            "mean_abs_error": mean_abs,
            "max_rel_error": max_rel,
            "position": str(idx),
            "passed": status
        })

    # Таблица
    df = pd.DataFrame(rows)

    print("\n==============================")
    print("СВОДНАЯ ТАБЛИЦА")
    print("==============================")

    print(df.to_string(index=False))

    # Сохранение CSV
    df.to_csv(
        "verification_openmp.csv",
        index=False
    )

    print("\nCSV сохранён:")
    print("verification_openmp.csv")