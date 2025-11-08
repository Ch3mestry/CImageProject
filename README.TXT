# CImageProject

Программа для обработки изображений на C++ с использованием Qt.

## Функциональность

- Открытие изображений (JPG, PNG, BMP)
- Масштабирование и поворот
- Фильтры: Grayscale, Gaussian Blur, Contrast Stretching, RGB Adjustment
- Сравнение "до/после"
- Сохранение результатов

## Сборка

```bash
mkdir build && cd build
cmake -G "MinGW Makefiles" ..
cmake --build .