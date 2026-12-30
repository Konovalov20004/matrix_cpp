# matrix_cpp

Учебная библиотека для работы с матрицами на C++20, построенная по паттерну CRTP (Curiously Recurring Template Pattern) с двумя стратегиями хранения данных
- `RawMatrix` — ручное управление памятью (`double`, Rule of Five).
- `VectorMatrix` — хранение на базе `stdvectordouble` (Rule of Zero).

Обе реализации наследуются от шаблонного базового класса `MatrixDerived` и поддерживают смешанные операции между собой (например, `RawMatrix + VectorMatrix`, `RawMatrix  VectorMatrix`, `EqMatrix`, `operator==`) за счёт шаблонов и концепта `IsMatrix`.

## Структура проекта

```text
.
├── CMakeLists.txt
├── matrix.h             # CRTP-база MatrixDerived, концепт IsMatrix и свободные операторы
├── raw_matrix.h         # Объявление RawMatrix (Rule of Five)
├── raw_matrix.cpp       # Реализация RawMatrix
├── vector_matrix.h      # Объявление VectorMatrix (Rule of Zero)
├── vector_matrix.cpp    # Реализация VectorMatrix
└── tests
    └── test_matrix.cpp  # Набор unit-тестов GoogleTest (30 тестов)
```

## Возможности API

### Базовый класс `MatrixDerived` (`matrix.h`)
- Доступ к размерам и изменение размера `GetRows()`, `GetCols()`, `SetRows(int)`, `SetCols(int)`, `Resize(int, int)`.
- Арифметика и сравнение
  - `EqMatrix(other)` и `operator==` (сравнение с точностью `1e-7`);
  - `SumMatrix(other)`  `operator+=`;
  - `SubMatrix(other)`  `operator-=`;
  - `MulNumber(double)`  `operator=`;
  - `MulMatrix(other)`  `operator=`.
- Матричные операции
  - `Transponse()` — возвращает новую транспонированную матрицу;
  - `TransponseSq()` — транспонирование квадратной матрицы на месте;
  - `Determinant()` — вычисление определителя методом Гаусса с выбором ведущего элемента;
  - `Complement()` — матрица алгебраических дополнений;
  - `InverseMatrix()` — обратная матрица методом Гаусса — Жордана.
- Свободные операторы (ограничены концептом `IsMatrix`) `+`, `-`, `` (матрица на матрицу и матрица на скаляр в обоих порядках), `==`.

### Реализации (`RawMatrix` и `VectorMatrix`)
- Индексация `operator()(int index)` (плоский индекс) и `operator()(int rows, int cols)` (row-major порядок).
- Прямой доступ к буферу `data()` (`double`  `const double`, `noexcept`).
- Обмен состояниями `Swap(...) noexcept`.

## Сборка и запуск тестов

Требования
- CMake = 3.16
- Компилятор с поддержкой C++20 (MSVC, GCC или Clang)
- Интернет-соединение при первой конфигурации (GoogleTest подтягивается автоматически через `FetchContent`)

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

При сборке включены предупреждения `W4` для MSVC и `-Wall -Wextra -Wpedantic` для GCCClang.