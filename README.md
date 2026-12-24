# PDM: система хранения CAD-файлов

Серверная часть (Linux, Docker) и клиент (Windows) для хранения файлов КОМПАС с версиями,
блокировкой «взят в работу», статусами и журналом действий.

Документы проекта:

- [SPEC.md](SPEC.md): требования
- [ARCHITECTURE.md](ARCHITECTURE.md): архитектура
- [PLAN.md](PLAN.md): пошаговый план реализации

Текущее состояние: этап 0.3 (DTO и JSON-сериализация в `common`).

## Структура

| Каталог | Назначение |
|---|---|
| `common/` | общая библиотека (типы, DTO), без зависимостей от Qt и Drogon |
| `server/datamanager/` | менеджер данных (бизнес-логика, БД, хранилище) |
| `server/gateway/` | шлюз (Drogon) |
| `client/` | клиент (Qt, Windows) |
| `docs/` | документация (появляется по мере этапов) |

## Требования

- CMake 3.21 или новее, компилятор с поддержкой C++17.
- Серверные части: Linux, GCC или Clang.
- Клиент: Windows, MinGW и Qt 6 (набор `mingw_64`).

## Сборка

Все команды выполняются из корня репозитория.

### Серверные части (Linux)

    cmake --preset linux-server
    cmake --build --preset linux-server
    ./build/linux-server/server/datamanager/pdm_datamanager
    ./build/linux-server/server/gateway/pdm_gateway

### Клиент (Windows, MinGW)

1. Скопируйте `CMakeUserPresets.json.example` в `CMakeUserPresets.json` и впишите свои пути
   к Qt и MinGW (файл не попадает в Git).
2. Сборка:

        cmake --preset windows-mingw-client-local
        cmake --build --preset windows-mingw-client-local
        build\windows-mingw-client-local\client\pdm_client.exe

Если Qt и MinGW уже доступны в `PATH` и `CMAKE_PREFIX_PATH`, можно использовать
прямо `windows-mingw-client` (без локальных путей).

## Тесты

Модульные тесты написаны на GoogleTest и запускаются через CTest.

    ctest --preset linux-server              # Linux (после сборки)
    ctest --preset windows-mingw-client      # Windows

Сторонние библиотеки (GoogleTest 1.14.0, nlohmann/json 3.11.3) берутся из системы, если установлены;
иначе скачиваются при конфигурации (нужен доступ в интернет). Отключить тесты: `-DPDM_BUILD_TESTS=OFF`.

## Работа в VS Code

Расширения «CMake Tools» и «C/C++». Пресеты из `CMakePresets.json` и `CMakeUserPresets.json`
подхватываются автоматически (команда «CMake: Select Configure Preset»).
