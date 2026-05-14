cd "$(dirname "$0")"

FILE="${1#--users_file=}"
[ -z "$FILE" ] && echo "Использование: ./start.sh --users_file=файл.txt" && exit 1

mkdir -p results

echo "Генерация трафика"
./cpp/build/traffic_model "$FILE"

MODEL=$(basename "$FILE" .txt)

echo "Анализ результатов"
python3 python/analyze.py "results/${MODEL}.csv" "$MODEL"

echo "Готово. Завершение"