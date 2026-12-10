# Лабораторная работа №4. Обобщённое программирование

Вариант 2: сортировки **Cocktail sort** и **Strand sort**, контейнер —
**ориентированный граф на матрице смежности**.

## Сборка и тесты

```bash
cd lab4
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Запуск консольного приложения:

```bash
./build/lab4_cli
```

Покрытие:

```bash
gcovr --root . --object-directory build \
      --filter '(src|include)/.*\.(cpp|hpp|tpp)$'
```

## Задание 1. Сортировки

Обе сортировки — шаблонные функции в глобальном пространстве имён. Для каждой
есть четыре перегрузки: по паре итераторов и по контейнеру, с компаратором и
без него. Без компаратора используется `std::less<>`, то есть порядок задаётся
`operator<`.

```cpp
template <typename Iterator, typename Compare>
void cocktail_sort(Iterator first, Iterator last, Compare compare);

template <typename Iterator>
void cocktail_sort(Iterator first, Iterator last);

template <typename Container, typename Compare>
void cocktail_sort(Container& container, Compare compare);

template <typename Container>
void cocktail_sort(Container& container);
```

Аналогичный набор есть у `strand_sort`. Функции работают с массивами, `std::vector`,
`std::list` и другими контейнерами, а также с поддиапазонами итераторов.

### Свойства алгоритмов

| Алгоритм | Сложность (худший случай) | Доп. память | Устойчивость |
|---|---|---:|---|
| Cocktail sort | O(n²) сравнений и обменов | O(1) | устойчивая |
| Strand sort | O(n²) | O(n) | устойчивая |

Cocktail sort — двунаправленная пузырьковая сортировка: за проход проходит
слева направо, затем справа налево, сужая границы. Если обменов не было,
работа завершается досрочно.

Strand sort рекурсивно выделяет из последовательности возрастающие подпоследовательности
(«пряди») и сливает их. Внутри используется `std::vector` значений, поэтому
требуется копируемость элементов.

### Демонстрационный класс `Book`

```cpp
class Book {
public:
    Book(std::string title, std::string author, int year, int pages);

    const std::string& title() const;
    const std::string& author() const;
    int year() const;
    int pages() const;
    // операторы сравнения ==, !=, <, >, <=, >=
};
```

Естественный порядок: год → автор → название → число страниц. Проверка
корректности полей выполняется в конструкторе, при ошибке выбрасывается
`InvalidBookException`.

## Задание 2. Граф

`DirectedGraph<T>` — ориентированный простой граф на матрице смежности.
Один параметр шаблона задаёт тип значения вершины. Значения вершин уникальны,
петли и параллельные рёбра запрещены. Внутреннее представление скрыто:
`vertices_`, `adjacency_` и `indices_` находятся в `private`.

### Основные операции

```cpp
bool empty() const;
void clear();

bool contains_vertex(const vertex_type& vertex) const;
bool contains_edge(const vertex_type& from, const vertex_type& to) const;

size_type vertex_count() const;
size_type edge_count() const;

size_type in_degree(const vertex_type& vertex) const;
size_type out_degree(const vertex_type& vertex) const;
size_type vertex_degree(const vertex_type& vertex) const;
size_type edge_degree(const vertex_type& from, const vertex_type& to) const;

void add_vertex(const vertex_type& vertex);
void remove_vertex(const vertex_type& vertex);
void add_edge(const vertex_type& from, const vertex_type& to);
void remove_edge(const vertex_type& from, const vertex_type& to);
```

Степень вершины — сумма входящей и исходящей степеней. Степень ребра —
количество других рёбер, имеющих с ним хотя бы одну общую вершину.

### Итераторы

Для каждого вида перебора есть обычная, константная и обратная версии.
Все итераторы двунаправленные (`std::bidirectional_iterator_tag`), поэтому
поддерживают `++`, `--`, пост-формы, `*`, `->`, `==`, `!=` и совместимы с
алгоритмами STL.

| Что перебирается | Прямой обход | Обратный обход |
|---|---|---|
| Вершины | `begin` / `end` | `rbegin` / `rend` |
| Все рёбра (`std::pair<T, T>`) | `edges_begin` / `edges_end` | `edges_rbegin` / `edges_rend` |
| Рёбра, инцидентные вершине | `incident_edges_begin(v)` / `..._end(v)` | `..._rbegin(v)` / `..._rend(v)` |
| Смежные вершины | `adjacent_vertices_begin(v)` / `..._end(v)` | `..._rbegin(v)` / `..._rend(v)` |

Инцидентные рёбра выдаются сначала исходящие, затем входящие. Смежные
вершины — только исходящие соседи.

Удаление по итератору возвращает итератор на следующий элемент, как `erase`
в STL:

```cpp
vertex_iterator remove_vertex(vertex_iterator position);
edge_iterator remove_edge(edge_iterator position);
```

### Сравнение и вывод

Шесть операторов сравнения реализованы семантически, то есть независимо от
порядка добавления вершин и рёбер. Граф приводится к канонической форме:
отсортированные вершины плюс отсортированный список пар позиций, после чего
формы сравниваются лексикографически.

`operator<<` построен через `std::for_each` и итераторы:

```text
V{1, 2, 3, 4} E{1 -> 2, 1 -> 3, 2 -> 3, 3 -> 1, 3 -> 4}
```

### Исключения

Все исключения наследуются от `Lab4Exception`:

- `InvalidBookException`;
- `GraphException`;
- `VertexNotFoundException`;
- `EdgeNotFoundException`;
- `DuplicateVertexException`;
- `DuplicateEdgeException`;
- `LoopEdgeException`;
- `InvalidIteratorException` — итератор от другого графа, `end()`,
  созданный по умолчанию или устаревший.

## Консольное приложение

`lab4_cli` демонстрирует обе части задания.

**Сортировки:**

1. Cocktail sort — целые числа (ввод с клавиатуры);
2. Strand sort — целые числа;
3. Cocktail sort — книги в естественном порядке;
4. Strand sort — книги по убыванию страниц;
5. Cocktail sort — вещественные числа (готовый набор);
6. Strand sort — вещественные числа (готовый набор).

**Граф:** просмотр, добавление и удаление вершин и рёбер, степени вершины и
ребра, перебор всеми видами итераторов, удаление по итератору, сравнение с
демонстрационным графом и очистка.

## Структура проекта

```text
lab4/
├── app/main.cpp                     # консольное приложение
├── include/
│   ├── exceptions/Lab4Exceptions.hpp
│   ├── graph/DirectedGraph.hpp      # объявление шаблона и итераторов
│   ├── graph/DirectedGraph.tpp      # реализация шаблона
│   ├── model/Book.hpp
│   ├── sorting/CocktailSort.hpp
│   ├── sorting/CocktailSort.tpp
│   ├── sorting/StrandSort.hpp
│   └── sorting/StrandSort.tpp
├── src/
│   ├── exceptions/Lab4Exceptions.cpp
│   └── model/Book.cpp
└── tests/                           # Catch2, разбиты по темам
```

## CI

`.github/workflows/lab4.yml` выполняет lint (`cppcheck`), сборку, тесты,
проверку покрытия не ниже 90% и публикует Release с бинарником `lab4_cli`.
