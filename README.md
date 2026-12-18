# Market Data Engine

Инструменты на C++23 для обработки биржевых данных и бэктестинга торговых правил.
Первый модуль — `csv_median_calculator`: инкрементальная медиана цен по CSV-файлам с потоковыми
данными торгов. Полное ТЗ — в [specs.md](specs.md).

> **О проекте.** Это учебный проект, сделанный в имитации командной работы: роли тимлида, ревьюера,
> QA и заказчика играет AI-агент. Стартовый каркас тоже написан агентом — такие коммиты помечены
> трейлером `Simulated-by:`. Остальной код написан автором репозитория.

## Описание приложения

_TODO: дописать, когда будет готов MVP._

## Требования

- CMake 3.23+
- Компилятор с поддержкой C++23 (проверено: Apple Clang 21)
- Ninja (необязательно, но быстрее)
- Доступ в интернет при первой сборке: зависимости (spdlog, toml++, Boost.Program_options, Catch2)
  скачиваются через FetchContent

## Сборка проекта

- Если Ninja не используется, необходимо убрать флаг `-G Ninja`.
- Если осталась папка `build/` от предыдущей конфигурации, удалите её (`rm -rf build`),
  новые инструкции используют изолированные папки `build/release` и `build/debug`.

### Debug

Сборка:

```bash
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug
```

Тесты:

```bash
ctest --test-dir build/debug --output-on-failure
```

### Release

Сборка:

```bash
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/release
```

Тесты:

```bash
ctest --test-dir build/release --output-on-failure
```

## Запуск приложения

```bash
./build/release/csv_median_calculator -config config.toml
```

- Команда применяется для запуска сборки Release, для запуска сборки Debug выбрать папку: `./build/debug/csv_median_calculator`

_TODO: описать поведение без аргументов (MDE-3)._

## Разработка

В репозитории настроен CI на GitHub Actions: каждый Pull Request в `main` автоматически запускает сборку проекта и тесты в двух конфигурациях — Debug и Release (Ubuntu 24.04, GCC 14). Слияние PR блокируется, пока обе проверки не станут зелёными.
Результаты проверок смотрите в Checks в PR. Логи упавшего прогона смотрите в Actions (полный вывод и причина).

## Формат конфигурации

См. [config.toml](config.toml) и specs.md, раздел 2.2.

_TODO: описать все параметры (MDE-3)._

### Секция `[logging]` (необязательная)

- `level` — минимальный уровень сообщений: `trace`, `debug`, `info`, `warn`, `error`, `critical`, `off`.
  По умолчанию `info`.
- `pattern` — шаблон строки лога в [синтаксисе spdlog](https://github.com/gabime/spdlog/wiki/Custom-formatting).
  По умолчанию `[%Y-%m-%d %H:%M:%S.%e] [%l] %v` (specs.md, раздел 5.3).

Сообщения уровня `error` и `critical` пишутся в stderr, остальные — в stdout.

## Примеры

Маленькие входные файлы — в `examples/input/`.

_TODO: пример выходного файла (MDE-9)._

## Принятые решения

_Здесь фиксируем ответы заказчика на вопросы по ТЗ и архитектурные решения._
