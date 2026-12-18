# Водяной знак на BMP

Программа смешивает исходное изображение и водяной знак в пропорции 50 на 50 и сохраняет результат в BMP. Входные файлы должны иметь одинаковые размеры. Поддерживаются несжатые 24-битные BMP с 40-байтным заголовком BITMAPINFOHEADER и положительной высотой.

## Сборка и запуск

Нужны компилятор с поддержкой C++17 и CMake 3.24 или новее. При первой сборке с тестами CMake загрузит GoogleTest. Выполните команды из корня проекта.

```sh
cmake -S . -B build
cmake --build build
./build/watermark examples/lion/original.bmp examples/lion/watermark.bmp result.bmp
ctest --test-dir build --output-on-failure
```

Программа принимает пути к исходнику, знаку и выходному BMP в указанном порядке.

## Примеры

| Пример | Исходник | Водяной знак | Эталон |
| --- | --- | --- | --- |
| Портрет с надписью BMP | [BMP](examples/brba/original.bmp) | [BMP](examples/brba/watermark.bmp) | [BMP](examples/brba/expected.bmp) |
| Лев с буквой W | [BMP](examples/lion/original.bmp) | [BMP](examples/lion/watermark.bmp) | [BMP](examples/lion/expected.bmp) |
| ИТМО ОП | [BMP](examples/codestyle/original.bmp) | [BMP](examples/codestyle/watermark.bmp) | [BMP](examples/codestyle/expected.bmp) |

## Тесты

Юнит-тесты на GoogleTest проверяют порядок пикселей, сохранение изменённого BMP, повреждённые файлы, усреднение каналов и несовпадение размеров. CTest также запускает программу на обоих примерах и побайтово сравнивает результаты с эталонами. GitHub Actions выполняет эти проверки при отправке изменений в `main` и в запросах на слияние в `main`.

## Модули и роли

- Студент 1 (`kewldan`) — `bmp`. Чтение и запись BMP с учётом обратного порядка строк и выравнивания по 4 байтам.
- Студент 2 (`MrFome14`) — `watermark`. Усреднение цветовых каналов и тестовые изображения.
- Студент 3 (`xiner`) — `main`. Аргументы, обработка ошибок, сборка, CI и README.
