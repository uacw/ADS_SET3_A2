import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import os

# --- 1. Загрузка данных ---
csv_file = 'sort_timings.csv'
if not os.path.exists(csv_file):
    print(f"Ошибка: Файл {csv_file} не найден.")
    print("Сначала запустите C++ программу и перенаправьте ее вывод в этот файл:")
    print("C:\\...\\SortTester.exe > sort_timings.csv")
    exit()

df = pd.read_csv(csv_file)

# --- 2. Настройка графиков ---
sns.set_theme(style="whitegrid")
data_types = df['DataType'].unique()
thresholds = df[df['SortType'] == 'Hybrid']['Threshold'].unique()

# --- 3. Построение графиков ---
for data_type in data_types:
    plt.figure(figsize=(14, 8))

    # Фильтруем данные по типу
    df_type = df[df['DataType'] == data_type]

    # Рисуем Standard Merge Sort
    df_std = df_type[df_type['SortType'] == 'Standard']
    sns.lineplot(data=df_std, x='N', y='Time_ms', label='Standard MergeSort',
                 linewidth=2.5, color='black', linestyle='--')

    # Рисуем все гибридные сортировки
    df_hyb = df_type[df_type['SortType'] == 'Hybrid']
    sns.lineplot(data=df_hyb, x='N', y='Time_ms', hue='Threshold',
                 palette='viridis', linewidth=1.5, alpha=0.9)

    plt.title(f'Сравнение MergeSort (DataType: {data_type})', fontsize=16)
    plt.xlabel('Размер массива (N)', fontsize=12)
    plt.ylabel('Медианное время (ms)', fontsize=12)
    plt.legend(title='Тип / Порог (k)', loc='upper left')

    # Сохраняем график
    output_filename = f'chart_{data_type}.png'
    plt.savefig(output_filename)
    print(f"График сохранен: {output_filename}")

print("Построение графиков завершено.")