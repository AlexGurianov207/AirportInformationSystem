# Информационная система аэропорта

## Описание проекта

Десктопное приложение на Qt6 и C++20 для управления рейсами, бронирования мест и отображения информации о рейсах.

### Основной функционал

- Управление рейсами (добавление, редактирование, удаление)
- Бронирование мест в самолетах
- Поиск рейсов (по номеру, городу, маршруту)
- Табло рейсов (отправление/прибытие)
- Автоматическое сохранение данных в JSON

## Требования

- **CMake** 3.16 или выше
- **Qt6** с компонентами Core и Widgets
- **Компилятор C++20**: MSVC 2019+, GCC 10+, или Clang 12+

## Инструкция по запуску

### 1. Установка Qt6

Скачайте и установите Qt6 с [официального сайта](https://www.qt.io/download).

**Стандартные пути установки:**
- Windows: `C:/Qt/6.x.x/msvc2019_64` или `C:/Qt/6.x.x/mingw_64`
- Linux: `/opt/Qt/6.x.x/gcc_64`
- macOS: `~/Qt/6.x.x/macos`

### 2. Клонирование репозитория

```bash
git clone https://github.com/ВАШ_USERNAME/AirportInformationSystem.git
cd AirportInformationSystem
```

### 3. Сборка проекта

```bash
# Создайте папку для сборки
mkdir build
cd build

# Настройте проект (укажите путь к Qt6)
cmake .. -DCMAKE_PREFIX_PATH="ПУТЬ_К_QT6"

# Соберите проект
cmake --build . --config Release
```

**Пример для Windows:**
```bash
cmake .. -DCMAKE_PREFIX_PATH="C:/Qt/6.7.0/msvc2019_64"
cmake --build . --config Release
```

**Пример для Linux:**
```bash
cmake .. -DCMAKE_PREFIX_PATH="/opt/Qt/6.7.0/gcc_64"
cmake --build . -j$(nproc)
```

### 4. Запуск приложения

**Windows:**
```bash
.\Release\AirportSystem.exe
```

**Linux/macOS:**
```bash
./AirportSystem
```

### Альтернативный способ: Qt Creator

1. Откройте Qt Creator
2. File → Open File or Project → выберите `CMakeLists.txt`
3. Настройте Kit (компилятор и Qt6)
4. Нажмите "Configure Project"
5. Соберите: **Ctrl+B**
6. Запустите: **Ctrl+R**

## Анализ кода

Проект интегрирован с SonarCloud для анализа качества кода:

🔗 **[SonarCloud Dashboard](https://sonarcloud.io/summary/overall?id=AlexGurianov207_AirportInformationSystem&branch=main)**

## Структура проекта

```
AirportInformationSystem/
├── includes/              # Заголовочные файлы (.h)
│   ├── models/            # Модели данных
│   ├── services/          # Бизнес-логика
│   ├── views/             # UI представления
│   ├── dialogs/           # Диалоговые окна
│   ├── exceptions/        # Исключения
│   └── utils/             # Утилиты
├── src/                   # Исходные файлы (.cpp)
│   ├── main.cpp           # Точка входа
│   ├── models/
│   ├── services/
│   ├── views/
│   ├── dialogs/
│   ├── exceptions/
│   └── utils/
└── CMakeLists.txt         # Конфигурация сборки
```

## Решение проблем

### Ошибка: "Could not find Qt6"
Укажите путь к Qt6 явно через `-DCMAKE_PREFIX_PATH`. Убедитесь, что в указанной папке есть подпапка `lib/cmake/Qt6`.

### Ошибка: "C++20 not supported"
Обновите компилятор до версии, поддерживающей C++20 (MSVC 2019+, GCC 10+, Clang 12+).

---

**Примечание**: При первом запуске приложение создаст файл `flights.json` для хранения данных о рейсах.
