# list-node-serialization
# Сериализация двусвязного списка с произвольными ссылками

## Описание
Реализация тестового задания на C++:
- чтение списка из `inlet.in` (формат: `<data>;<rand_index>`)
- построение двусвязного списка `ListNode` (`prev`, `next`, `rand`)
- сериализация в бинарный файл `outlet.out`
- десериализация обратно с восстановлением ссылок

## Формат входного файла
Каждая строка:
`<data>;<rand_index>`

Где:
- `data` — строка (UTF-8)
- `rand_index` — индекс узла, на который указывает `rand`, или `-1`

Пример:
```text
apple;2
banana;-1
carrot;1
```

### Cборка
#### MSYS2 / MinGW
```powershell
g++ test_task.cpp -std=c++17 -O2 -o test_task.exe
```

### Запуск
```powershell
./test_task.exe
```

### Cтек

- C++17
- STL (vector, unordered_map, fstream)
