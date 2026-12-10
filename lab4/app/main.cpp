#include "Book.hpp"
#include "CocktailSort.hpp"
#include "DirectedGraph.hpp"
#include "Lab4Exceptions.hpp"
#include "StrandSort.hpp"

#include <exception>
#include <initializer_list>
#include <iostream>
#include <iterator>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

namespace {

constexpr int MENU_EXIT = 0;
constexpr int MENU_SORTING = 1;
constexpr int MENU_GRAPH = 2;

constexpr int SORT_BACK = 0;
constexpr int SORT_COCKTAIL_NUMBERS = 1;
constexpr int SORT_STRAND_NUMBERS = 2;
constexpr int SORT_COCKTAIL_BOOKS = 3;
constexpr int SORT_STRAND_BOOKS = 4;
constexpr int SORT_COCKTAIL_DOUBLES = 5;
constexpr int SORT_STRAND_DOUBLES = 6;

constexpr int GRAPH_BACK = 0;
constexpr int GRAPH_SHOW = 1;
constexpr int GRAPH_ADD_VERTEX = 2;
constexpr int GRAPH_REMOVE_VERTEX = 3;
constexpr int GRAPH_ADD_EDGE = 4;
constexpr int GRAPH_REMOVE_EDGE = 5;
constexpr int GRAPH_VERTEX_DEGREE = 6;
constexpr int GRAPH_EDGE_DEGREE = 7;
constexpr int GRAPH_ITERATORS = 8;
constexpr int GRAPH_COMPARE = 9;
constexpr int GRAPH_CLEAR = 10;

constexpr int ITER_BACK = 0;
constexpr int ITER_VERTICES = 1;
constexpr int ITER_VERTICES_REVERSE = 2;
constexpr int ITER_EDGES = 3;
constexpr int ITER_EDGES_REVERSE = 4;
constexpr int ITER_INCIDENT = 5;
constexpr int ITER_ADJACENT = 6;
constexpr int ITER_REMOVE_FIRST_VERTEX = 7;
constexpr int ITER_REMOVE_LAST_VERTEX = 8;
constexpr int ITER_REMOVE_FIRST_EDGE = 9;
constexpr int ITER_REMOVE_LAST_EDGE = 10;

constexpr int MIN_MENU_ITEM = 0;
constexpr int MIN_VERTEX_VALUE = -1000;
constexpr int MAX_VERTEX_VALUE = 1000;

using IntGraph = DirectedGraph<int>;

std::string trim(const std::string& text) {
    const std::size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    const std::size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

std::optional<std::string> read_line(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        return std::nullopt;
    }
    return line;
}

std::optional<int> read_number(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        const auto line = read_line(prompt);
        if (!line) {
            return std::nullopt;
        }
        std::istringstream stream(trim(*line));
        int value = 0;
        std::string extra;
        if (stream >> value && !(stream >> extra) && value >= minimum && value <= maximum) {
            return value;
        }
        std::cout << "Введите целое число от " << minimum << " до " << maximum << ".\n";
    }
}

std::optional<std::vector<int>> read_values(const std::string& prompt) {
    while (true) {
        const auto line = read_line(prompt);
        if (!line) {
            return std::nullopt;
        }
        std::istringstream stream(trim(*line));
        std::vector<int> values;
        int value = 0;
        while (stream >> value) {
            values.push_back(value);
        }
        if (!values.empty() && stream.eof()) {
            return values;
        }
        std::cout << "Введите целые числа через пробел.\n";
    }
}

template <typename T>
void print_values(const std::string& label, const std::vector<T>& values) {
    std::cout << label << ":";
    for (const T& value : values) {
        std::cout << " " << value;
    }
    std::cout << "\n";
}

std::vector<Book> make_books() {
    return {
        Book{"Мастер и Маргарита", "Михаил Булгаков", 1967, 480},
        Book{"Преступление и наказание", "Фёдор Достоевский", 1866, 671},
        Book{"Война и мир", "Лев Толстой", 1869, 1225},
        Book{"Евгений Онегин", "Александр Пушкин", 1833, 224},
        Book{"Отцы и дети", "Иван Тургенев", 1862, 288},
    };
}

std::vector<double> make_doubles() {
    return {3.5, -1.25, 2.0, 0.0, -7.75, 2.5};
}

void print_books(const std::vector<Book>& books) {
    for (const Book& book : books) {
        std::cout << "  " << book << "\n";
    }
}

void cocktail_numbers_action() {
    const auto values = read_values("Целые числа через пробел: ");
    if (!values) {
        return;
    }
    std::vector<int> sorted = *values;
    cocktail_sort(sorted);
    print_values("Исходные", *values);
    print_values("Cocktail sort", sorted);
}

void strand_numbers_action() {
    const auto values = read_values("Целые числа через пробел: ");
    if (!values) {
        return;
    }
    std::vector<int> sorted = *values;
    strand_sort(sorted);
    print_values("Исходные", *values);
    print_values("Strand sort", sorted);
}

void cocktail_doubles_action() {
    std::vector<double> values = make_doubles();
    print_values("Исходные", values);
    cocktail_sort(values);
    print_values("Cocktail sort", values);
}

void strand_doubles_action() {
    std::vector<double> values = make_doubles();
    print_values("Исходные", values);
    strand_sort(values);
    print_values("Strand sort", values);
}

void cocktail_books_action() {
    std::vector<Book> books = make_books();
    std::cout << "Исходные книги:\n";
    print_books(books);
    cocktail_sort(books);
    std::cout << "После cocktail sort (год, автор, название, страницы):\n";
    print_books(books);
}

void strand_books_action() {
    std::vector<Book> books = make_books();
    std::cout << "Исходные книги:\n";
    print_books(books);
    strand_sort(books, [](const Book& left, const Book& right) {
        if (left.pages() != right.pages()) {
            return left.pages() > right.pages();
        }
        return left.title() < right.title();
    });
    std::cout << "После strand sort (по убыванию страниц):\n";
    print_books(books);
}

IntGraph make_demo_graph() {
    IntGraph graph;
    for (const int vertex : {1, 2, 3, 4}) {
        graph.add_vertex(vertex);
    }
    graph.add_edge(1, 2);
    graph.add_edge(2, 3);
    graph.add_edge(3, 1);
    graph.add_edge(3, 4);
    return graph;
}

void show_graph_action(const IntGraph& graph) {
    if (graph.empty()) {
        std::cout << "Граф пуст.\n";
        return;
    }
    std::cout << graph << "\n";
}

void add_vertex_action(IntGraph& graph) {
    const auto vertex = read_number("Значение вершины: ", MIN_VERTEX_VALUE, MAX_VERTEX_VALUE);
    if (!vertex) {
        return;
    }
    graph.add_vertex(*vertex);
    std::cout << "Вершина " << *vertex << " добавлена.\n";
}

void remove_vertex_action(IntGraph& graph) {
    const auto vertex = read_number("Значение вершины: ", MIN_VERTEX_VALUE, MAX_VERTEX_VALUE);
    if (!vertex) {
        return;
    }
    graph.remove_vertex(*vertex);
    std::cout << "Вершина " << *vertex << " удалена.\n";
}

void add_edge_action(IntGraph& graph) {
    const auto from = read_number("Начальная вершина: ", MIN_VERTEX_VALUE, MAX_VERTEX_VALUE);
    if (!from) {
        return;
    }
    const auto to = read_number("Конечная вершина: ", MIN_VERTEX_VALUE, MAX_VERTEX_VALUE);
    if (!to) {
        return;
    }
    graph.add_edge(*from, *to);
    std::cout << "Ребро " << *from << " -> " << *to << " добавлено.\n";
}

void remove_edge_action(IntGraph& graph) {
    const auto from = read_number("Начальная вершина: ", MIN_VERTEX_VALUE, MAX_VERTEX_VALUE);
    if (!from) {
        return;
    }
    const auto to = read_number("Конечная вершина: ", MIN_VERTEX_VALUE, MAX_VERTEX_VALUE);
    if (!to) {
        return;
    }
    graph.remove_edge(*from, *to);
    std::cout << "Ребро " << *from << " -> " << *to << " удалено.\n";
}

void vertex_degree_action(const IntGraph& graph) {
    const auto vertex = read_number("Значение вершины: ", MIN_VERTEX_VALUE, MAX_VERTEX_VALUE);
    if (!vertex) {
        return;
    }
    std::cout << "Степень вершины " << *vertex << ": входящая " << graph.in_degree(*vertex)
              << ", исходящая " << graph.out_degree(*vertex) << ", полная "
              << graph.vertex_degree(*vertex) << ".\n";
}

void edge_degree_action(const IntGraph& graph) {
    const auto from = read_number("Начальная вершина: ", MIN_VERTEX_VALUE, MAX_VERTEX_VALUE);
    if (!from) {
        return;
    }
    const auto to = read_number("Конечная вершина: ", MIN_VERTEX_VALUE, MAX_VERTEX_VALUE);
    if (!to) {
        return;
    }
    std::cout << "Степень ребра " << *from << " -> " << *to << ": "
              << graph.edge_degree(*from, *to) << ".\n";
}

void compare_graph_action(const IntGraph& graph) {
    const IntGraph sample = make_demo_graph();
    if (graph == sample) {
        std::cout << "Граф совпадает с демонстрационным.\n";
        return;
    }
    if (graph < sample) {
        std::cout << "Граф меньше демонстрационного.\n";
        return;
    }
    std::cout << "Граф больше демонстрационного.\n";
}

void clear_graph_action(IntGraph& graph) {
    graph.clear();
    std::cout << "Граф очищен.\n";
}

void print_vertices_action(const IntGraph& graph) {
    if (graph.empty()) {
        std::cout << "Вершин нет.\n";
        return;
    }
    std::cout << "Вершины:";
    for (const int vertex : graph) {
        std::cout << " " << vertex;
    }
    std::cout << "\n";
}

void print_vertices_reverse_action(const IntGraph& graph) {
    if (graph.empty()) {
        std::cout << "Вершин нет.\n";
        return;
    }
    std::cout << "Вершины в обратном порядке:";
    for (auto position = graph.rbegin(); position != graph.rend(); ++position) {
        std::cout << " " << *position;
    }
    std::cout << "\n";
}

void print_edges_action(const IntGraph& graph) {
    if (graph.edges_begin() == graph.edges_end()) {
        std::cout << "Рёбер нет.\n";
        return;
    }
    std::cout << "Рёбра:";
    for (auto position = graph.edges_begin(); position != graph.edges_end(); ++position) {
        const auto edge = *position;
        std::cout << " " << edge.first << " -> " << edge.second;
    }
    std::cout << "\n";
}

void print_edges_reverse_action(const IntGraph& graph) {
    if (graph.edges_rbegin() == graph.edges_rend()) {
        std::cout << "Рёбер нет.\n";
        return;
    }
    std::cout << "Рёбра в обратном порядке:";
    for (auto position = graph.edges_rbegin(); position != graph.edges_rend(); ++position) {
        const auto edge = *position;
        std::cout << " " << edge.first << " -> " << edge.second;
    }
    std::cout << "\n";
}

void print_incident_edges_action(const IntGraph& graph) {
    const auto vertex = read_number("Значение вершины: ", MIN_VERTEX_VALUE, MAX_VERTEX_VALUE);
    if (!vertex) {
        return;
    }
    auto position = graph.incident_edges_begin(*vertex);
    const auto finish = graph.incident_edges_end(*vertex);
    std::cout << "Инцидентные рёбра:";
    for (; position != finish; ++position) {
        const auto edge = *position;
        std::cout << " " << edge.first << " -> " << edge.second;
    }
    std::cout << "\n";
}

void print_adjacent_vertices_action(const IntGraph& graph) {
    const auto vertex = read_number("Значение вершины: ", MIN_VERTEX_VALUE, MAX_VERTEX_VALUE);
    if (!vertex) {
        return;
    }
    auto position = graph.adjacent_vertices_begin(*vertex);
    const auto finish = graph.adjacent_vertices_end(*vertex);
    std::cout << "Смежные вершины:";
    for (; position != finish; ++position) {
        std::cout << " " << *position;
    }
    std::cout << "\n";
}

void remove_first_vertex_action(IntGraph& graph) {
    if (graph.empty()) {
        std::cout << "Вершин нет.\n";
        return;
    }
    auto position = graph.begin();
    const int removed = *position;
    auto next = graph.remove_vertex(position);
    std::cout << "Удалена вершина " << removed << ".";
    if (next == graph.end()) {
        std::cout << " Вершин больше нет.\n";
    } else {
        std::cout << " Следующая вершина: " << *next << ".\n";
    }
}

void remove_last_vertex_action(IntGraph& graph) {
    if (graph.empty()) {
        std::cout << "Вершин нет.\n";
        return;
    }
    auto position = std::prev(graph.end());
    const int removed = *position;
    graph.remove_vertex(position);
    std::cout << "Удалена вершина " << removed << ".\n";
}

void remove_first_edge_action(IntGraph& graph) {
    if (graph.edges_begin() == graph.edges_end()) {
        std::cout << "Рёбер нет.\n";
        return;
    }
    auto position = graph.edges_begin();
    const auto removed = *position;
    auto next = graph.remove_edge(position);
    std::cout << "Удалено ребро " << removed.first << " -> " << removed.second << ".";
    if (next == graph.edges_end()) {
        std::cout << " Рёбер больше нет.\n";
    } else {
        const auto edge = *next;
        std::cout << " Следующее ребро: " << edge.first << " -> " << edge.second << ".\n";
    }
}

void remove_last_edge_action(IntGraph& graph) {
    if (graph.edges_begin() == graph.edges_end()) {
        std::cout << "Рёбер нет.\n";
        return;
    }
    auto position = std::prev(graph.edges_end());
    const auto removed = *position;
    graph.remove_edge(position);
    std::cout << "Удалено ребро " << removed.first << " -> " << removed.second << ".\n";
}

void print_sorting_menu() {
    std::cout << "\nСортировки\n"
              << "1. Cocktail sort — целые числа\n"
              << "2. Strand sort — целые числа\n"
              << "3. Cocktail sort — книги (естественный порядок)\n"
              << "4. Strand sort — книги (по убыванию страниц)\n"
              << "5. Cocktail sort — вещественные числа\n"
              << "6. Strand sort — вещественные числа\n"
              << "0. Назад\n";
}

bool sorting_menu() {
    while (true) {
        print_sorting_menu();
        const auto choice = read_number("Выбор: ", MIN_MENU_ITEM, SORT_STRAND_DOUBLES);
        if (!choice) {
            return false;
        }
        if (*choice == SORT_BACK) {
            return true;
        }
        try {
            switch (*choice) {
                case SORT_COCKTAIL_NUMBERS: cocktail_numbers_action(); break;
                case SORT_STRAND_NUMBERS: strand_numbers_action(); break;
                case SORT_COCKTAIL_BOOKS: cocktail_books_action(); break;
                case SORT_STRAND_BOOKS: strand_books_action(); break;
                case SORT_COCKTAIL_DOUBLES: cocktail_doubles_action(); break;
                case SORT_STRAND_DOUBLES: strand_doubles_action(); break;
                default: break;
            }
        } catch (const Lab4Exception& error) {
            std::cout << "Ошибка: " << error.what() << "\n";
        }
    }
}

void print_graph_menu() {
    std::cout << "\nГраф (ориентированный, матрица смежности)\n"
              << "1. Показать граф\n"
              << "2. Добавить вершину\n"
              << "3. Удалить вершину\n"
              << "4. Добавить ребро\n"
              << "5. Удалить ребро\n"
              << "6. Степени вершины\n"
              << "7. Степень ребра\n"
              << "8. Итераторы\n"
              << "9. Сравнить с демонстрационным графом\n"
              << "10. Очистить граф\n"
              << "0. Назад\n";
}

void print_iterators_menu() {
    std::cout << "\nИтераторы\n"
              << "1. Вершины в прямом порядке\n"
              << "2. Вершины в обратном порядке\n"
              << "3. Все рёбра\n"
              << "4. Все рёбра в обратном порядке\n"
              << "5. Рёбра, инцидентные вершине\n"
              << "6. Смежные вершины\n"
              << "7. Удалить первую вершину\n"
              << "8. Удалить последнюю вершину\n"
              << "9. Удалить первое ребро\n"
              << "10. Удалить последнее ребро\n"
              << "0. Назад\n";
}

bool iterators_menu(IntGraph& graph) {
    while (true) {
        print_iterators_menu();
        const auto choice = read_number("Выбор: ", MIN_MENU_ITEM, ITER_REMOVE_LAST_EDGE);
        if (!choice) {
            return false;
        }
        if (*choice == ITER_BACK) {
            return true;
        }
        try {
            switch (*choice) {
                case ITER_VERTICES: print_vertices_action(graph); break;
                case ITER_VERTICES_REVERSE: print_vertices_reverse_action(graph); break;
                case ITER_EDGES: print_edges_action(graph); break;
                case ITER_EDGES_REVERSE: print_edges_reverse_action(graph); break;
                case ITER_INCIDENT: print_incident_edges_action(graph); break;
                case ITER_ADJACENT: print_adjacent_vertices_action(graph); break;
                case ITER_REMOVE_FIRST_VERTEX: remove_first_vertex_action(graph); break;
                case ITER_REMOVE_LAST_VERTEX: remove_last_vertex_action(graph); break;
                case ITER_REMOVE_FIRST_EDGE: remove_first_edge_action(graph); break;
                case ITER_REMOVE_LAST_EDGE: remove_last_edge_action(graph); break;
                default: break;
            }
        } catch (const Lab4Exception& error) {
            std::cout << "Ошибка: " << error.what() << "\n";
        }
    }
}

bool graph_menu(IntGraph& graph) {
    while (true) {
        print_graph_menu();
        const auto choice = read_number("Выбор: ", MIN_MENU_ITEM, GRAPH_CLEAR);
        if (!choice)  return false;
        if (*choice == GRAPH_BACK)  return true;
        try {
            switch (*choice) {
                case GRAPH_SHOW: show_graph_action(graph); break;
                case GRAPH_ADD_VERTEX: add_vertex_action(graph); break;
                case GRAPH_REMOVE_VERTEX: remove_vertex_action(graph); break;
                case GRAPH_ADD_EDGE: add_edge_action(graph); break;
                case GRAPH_REMOVE_EDGE: remove_edge_action(graph); break;
                case GRAPH_VERTEX_DEGREE: vertex_degree_action(graph); break;
                case GRAPH_EDGE_DEGREE: edge_degree_action(graph); break;
                case GRAPH_ITERATORS:
                    if (!iterators_menu(graph)) {
                        return false;
                    }
                    break;
                case GRAPH_COMPARE: compare_graph_action(graph); break;
                case GRAPH_CLEAR: clear_graph_action(graph); break;
                default: break;
            }
        } catch (const Lab4Exception& error) {
            std::cout << "Ошибка: " << error.what() << "\n";
        }
    }
}

void print_main_menu(const IntGraph& graph) {
    std::cout << "Вершин: " << graph.vertex_count() << ", рёбер: " << graph.edge_count() << "\n"
              << "1. Сортировки\n" << "2. Граф\n" << "0. Выход\n";
}

}

int main() {
    IntGraph graph = make_demo_graph();
    bool running = true;

    while (running) {
        print_main_menu(graph);
        const auto choice = read_number("Выбор: ", MIN_MENU_ITEM, MENU_GRAPH);
        if (!choice || *choice == MENU_EXIT) {
            break;
        }
        try {
            switch (*choice) {
                case MENU_SORTING: running = sorting_menu(); break;
                case MENU_GRAPH: running = graph_menu(graph); break;
                default: break;
            }
        } catch (const std::exception& error) {
            std::cout << "Ошибка: " << error.what() << "\n";
        }
    }

    return 0;
}
