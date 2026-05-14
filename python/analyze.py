import sys
import csv
import matplotlib.pyplot as plt

def analyze(csv_path: str, model_name: str):
    timestamps = []
    sizes = []
    
    with open(csv_path, 'r') as f:
        reader = csv.reader(f)
        for row in reader:
            timestamps.append(float(row[0]))
            sizes.append(int(row[1]))
    
    avg_size = sum(sizes) / len(sizes)
    total_time = timestamps[-1] - timestamps[0] if len(timestamps) > 1 else timestamps[-1]
    avg_bitrate = (sum(sizes) * 8) / total_time if total_time > 0 else 0
    
    delays = [timestamps[i] - timestamps[i-1] for i in range(1, len(timestamps))]
    avg_delay = sum(delays) / len(delays) if delays else 0
    
    print(f"Модель: {model_name}")
    print(f"Средний размер пакета: {avg_size:.2f} байт")
    print(f"Средний битрейт: {avg_bitrate/1e6:.3f} мб/с")
    print(f"Средняя задержка между пакетами: {avg_delay*1000:.2f} мс")
    
    fig, axes = plt.subplots(1, 2)
    
    if delays:
        axes[0].hist([d * 1000 for d in delays], bins=50)
        axes[0].set_xlabel('Задержка (мс)')
        axes[0].set_ylabel('Количество')
    
    axes[1].hist(sizes, bins=50)
    axes[1].set_xlabel('Размер (байт)')
    axes[1].set_ylabel('Количество')
    
    output_png = csv_path.replace('.csv', '.png')
    plt.savefig(output_png)
    print(f"График сохранён: {output_png}")
    plt.show()

if __name__ == '__main__':
    if len(sys.argv) < 3:
        print("Использование: analyze.py <csv_file> <model_name>")
        sys.exit(1)
    analyze(sys.argv[1], sys.argv[2])