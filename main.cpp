#include <iostream>
#include <cstring>

using namespace std;

// Константы для размеров
const int MAX_SYMBOLS = 20;
const int MAX_PRODUCTIONS = 30;
const int MAX_RIGHT_PART = 10;
const int SYMBOL_LENGTH = 5;

// Структура для символа грамматики
struct Symbol {
    char name[SYMBOL_LENGTH];
    bool is_terminal;
    bool is_productive;
    bool is_reachable;
};

// Структура для правила грамматики
struct Production {
    char left[SYMBOL_LENGTH];
    char right[MAX_RIGHT_PART][SYMBOL_LENGTH];
    int right_count;
    bool is_active;
};

// Класс грамматики
class Grammar {
private:
    Symbol symbols[MAX_SYMBOLS];
    Production productions[MAX_PRODUCTIONS];
    int symbol_count;
    int production_count;
    char start_symbol[SYMBOL_LENGTH];

    // Поиск индекса символа по имени
    int find_symbol_index(const char* name) {
        for (int i = 0; i < symbol_count; i++) {
            if (strcmp(symbols[i].name, name) == 0) {
                return i;
            }
        }
        return -1;
    }

    // Проверка, является ли символ терминалом
    bool is_terminal(const char* name) {
        int idx = find_symbol_index(name);
        if (idx != -1) {
            return symbols[idx].is_terminal;
        }
        return false; // Если не найден, считаем нетерминалом
    }

    // Проверка, является ли правая часть производящей
    bool is_right_part_productive(char right[][SYMBOL_LENGTH], int count) {
        for (int i = 0; i < count; i++) {
            // Если нашли нетерминал, проверяем его продуктивность
            if (!is_terminal(right[i])) {
                int idx = find_symbol_index(right[i]);
                if (idx == -1 || !symbols[idx].is_productive) {
                    return false;
                }
            }
        }
        return true;
    }

public:
    Grammar() : symbol_count(0), production_count(0) {
        strcpy_s(start_symbol, "");
    }

    // Добавление символа
    void add_symbol(const char* name, bool terminal) {
        if (symbol_count < MAX_SYMBOLS) {
            strcpy_s(symbols[symbol_count].name, name);
            symbols[symbol_count].is_terminal = terminal;
            symbols[symbol_count].is_productive = terminal; 
            symbols[symbol_count].is_reachable = false; // Изначально все недостижимы
            symbol_count++;
        }
    }

    // Добавление правила
    void add_production(const char* left, const char* right_parts[], int part_count) {
        if (production_count < MAX_PRODUCTIONS) {
            strcpy_s(productions[production_count].left, left);
            productions[production_count].right_count = part_count;
            productions[production_count].is_active = true;

            for (int i = 0; i < part_count; i++) {
                strcpy_s(productions[production_count].right[i], right_parts[i]);
            }
            production_count++;
        }
    }

    // Установка начального символа
    void set_start_symbol(const char* start) {
        strcpy_s(start_symbol, start);
    }

    // Алгоритм удаления бесплодных символов
    void remove_unproductive_symbols() {
        bool changed;
        int iteration = 0;

        cout << "=== Алгоритм удаления бесплодных символов ===" << endl;

        do {
            changed = false;
            iteration++;
            cout << "Итерация " << iteration << ": ";

            // Проходим по всем правилам
            for (int i = 0; i < production_count; i++) {
                if (!productions[i].is_active) continue;

                char* left = productions[i].left;
                int left_idx = find_symbol_index(left);

                // Если символ уже производящий, пропускаем
                if (symbols[left_idx].is_productive) continue;

                // Проверяем правую часть
                if (is_right_part_productive(productions[i].right, productions[i].right_count)) {
                    symbols[left_idx].is_productive = true;
                    changed = true;
                    cout << left << " ";
                }
            }
            cout << endl;

        } while (changed && iteration < MAX_SYMBOLS);

        // Деактивируем правила с бесплодными символами
        remove_unproductive_productions();

        cout << "Алгоритм завершен за " << iteration << " итераций" << endl;
    }

    // Удаление правил с бесплодными символами
    void remove_unproductive_productions() {
        for (int i = 0; i < production_count; i++) {
            if (!productions[i].is_active) continue;

            char* left = productions[i].left;
            int left_idx = find_symbol_index(left);

            // Деактивируем правила с бесплодными левыми частями
            if (!symbols[left_idx].is_productive) {
                productions[i].is_active = false;
                continue;
            }

            // Деактивируем правила, содержащие бесплодные символы в правой части
            for (int j = 0; j < productions[i].right_count; j++) {
                if (!is_terminal(productions[i].right[j])) {
                    int right_idx = find_symbol_index(productions[i].right[j]);
                    if (right_idx != -1 && !symbols[right_idx].is_productive) {
                        productions[i].is_active = false;
                        break;
                    }
                }
            }
        }
    }

    // Алгоритм удаления недостижимых символов
    void remove_unreachable_symbols() {
        bool changed;
        int iteration = 0;

        cout << "\n=== Алгоритм удаления недостижимых символов ===" << endl;

        // Начальный символ всегда достижим
        int start_idx = find_symbol_index(start_symbol);
        if (start_idx != -1) {
            symbols[start_idx].is_reachable = true;
        }

        do {
            changed = false;
            iteration++;
            cout << "Итерация " << iteration << ": ";

            // Проходим по всем активным правилам
            for (int i = 0; i < production_count; i++) {
                if (!productions[i].is_active) continue;

                char* left = productions[i].left;
                int left_idx = find_symbol_index(left);

                // Если левая часть достижима, проверяем правую часть
                if (symbols[left_idx].is_reachable) {
                    for (int j = 0; j < productions[i].right_count; j++) {
                        int right_idx = find_symbol_index(productions[i].right[j]);
                        if (right_idx != -1 && !symbols[right_idx].is_reachable) {
                            symbols[right_idx].is_reachable = true;
                            changed = true;
                            cout << productions[i].right[j] << " ";
                        }
                    }
                }
            }
            cout << endl;

        } while (changed && iteration < MAX_SYMBOLS);

        // Деактивируем правила с недостижимыми символами
        remove_unreachable_productions();

    }

    // Удаление правил с недостижимыми символами
    void remove_unreachable_productions() {
        for (int i = 0; i < production_count; i++) {
            if (!productions[i].is_active) continue;

            char* left = productions[i].left;
            int left_idx = find_symbol_index(left);

            // Деактивируем правила с недостижимыми левыми частями
            if (!symbols[left_idx].is_reachable) {
                productions[i].is_active = false;
                continue;
            }

            // Деактивируем правила, содержащие недостижимые символы в правой части
            for (int j = 0; j < productions[i].right_count; j++) {
                if (!is_terminal(productions[i].right[j])) {
                    int right_idx = find_symbol_index(productions[i].right[j]);
                    if (right_idx != -1 && !symbols[right_idx].is_reachable) {
                        productions[i].is_active = false;
                        break;
                    }
                }
            }
        }
    }

    // Вывод грамматики
    void print_grammar() {
        cout << "\n=== Текущая грамматика ===" << endl;

        cout << "Правила:" << endl;
        for (int i = 0; i < production_count; i++) {
            if (productions[i].is_active) {
                cout << productions[i].left << " -> ";
                for (int j = 0; j < productions[i].right_count; j++) {
                    cout << productions[i].right[j];
                    if (j < productions[i].right_count - 1) cout << " ";
                }
                cout << endl;
            }
        }
    }

    // Полная очистка грамматики
    void clean_grammar() {
        print_grammar();
        remove_unproductive_symbols();
        print_grammar();
        remove_unreachable_symbols();
        print_grammar();
    }
};

void test_grammar_1() {

    cout << "ТЕСТ ГРАММАТИКИ 1" << endl;

    Grammar grammar;

    // Добавляем терминалы
    grammar.add_symbol("a", true);
    grammar.add_symbol("b", true);
    grammar.add_symbol("c", true);

    // Добавляем нетерминалы
    grammar.add_symbol("S", false);
    grammar.add_symbol("A", false);
    grammar.add_symbol("B", false);
    grammar.add_symbol("C", false);
    grammar.add_symbol("D", false);
    grammar.add_symbol("E", false);
    grammar.add_symbol("F", false);
    grammar.add_symbol("G", false);

    grammar.set_start_symbol("S");

    // S → aAbB|E
    const char* s1[] = { "a", "A", "b", "B" };
    const char* s2[] = { "E" };
    grammar.add_production("S", s1, 4);
    grammar.add_production("S", s2, 1);

    // A → BCa|a
    const char* a1[] = { "B", "C", "a" };
    const char* a2[] = { "a" };
    grammar.add_production("A", a1, 3);
    grammar.add_production("A", a2, 1);

    // B → ACb|b
    const char* b1[] = { "A", "C", "b" };
    const char* b2[] = { "b" };
    grammar.add_production("B", b1, 3);
    grammar.add_production("B", b2, 1);

    // C → A|B|bA|aB|cC|aE|bE
    const char* c1[] = { "A" };
    const char* c2[] = { "B" };
    const char* c3[] = { "b", "A" };
    const char* c4[] = { "a", "B" };
    const char* c5[] = { "c", "C" };
    const char* c6[] = { "a", "E" };
    const char* c7[] = { "b", "E" };
    grammar.add_production("C", c1, 1);
    grammar.add_production("C", c2, 1);
    grammar.add_production("C", c3, 2);
    grammar.add_production("C", c4, 2);
    grammar.add_production("C", c5, 2);
    grammar.add_production("C", c6, 2);
    grammar.add_production("C", c7, 2);

    // D → c|Fb|Fa
    const char* d1[] = { "c" };
    const char* d2[] = { "F", "b" };
    const char* d3[] = { "F", "a" };
    grammar.add_production("D", d1, 1);
    grammar.add_production("D", d2, 2);
    grammar.add_production("D", d3, 2);

    // E → Ea|Eb|Ec|ED|FG|DG
    const char* e1[] = { "E", "a" };
    const char* e2[] = { "E", "b" };
    const char* e3[] = { "E", "c" };
    const char* e4[] = { "E", "D" };
    const char* e5[] = { "F", "G" };
    const char* e6[] = { "D", "G" };
    grammar.add_production("E", e1, 2);
    grammar.add_production("E", e2, 2);
    grammar.add_production("E", e3, 2);
    grammar.add_production("E", e4, 2);
    grammar.add_production("E", e5, 2);
    grammar.add_production("E", e6, 2);

    // F → BC|AC|DC|EC
    const char* f1[] = { "B", "C" };
    const char* f2[] = { "A", "C" };
    const char* f3[] = { "D", "C" };
    const char* f4[] = { "E", "C" };
    grammar.add_production("F", f1, 2);
    grammar.add_production("F", f2, 2);
    grammar.add_production("F", f3, 2);
    grammar.add_production("F", f4, 2);

    // G → Ga|Gb|Gc|GD
    const char* g1[] = { "G", "a" };
    const char* g2[] = { "G", "b" };
    const char* g3[] = { "G", "c" };
    const char* g4[] = { "G", "D" };
    grammar.add_production("G", g1, 2);
    grammar.add_production("G", g2, 2);
    grammar.add_production("G", g3, 2);
    grammar.add_production("G", g4, 2);

    grammar.clean_grammar();
}

// Функция для тестирования грамматики 2
void test_grammar_2() {

    cout << "ТЕСТ ГРАММАТИКИ 2" << endl;

    Grammar grammar;

    // Добавляем терминалы
    grammar.add_symbol("b", true);
    grammar.add_symbol("c", true);
    grammar.add_symbol("d", true);
    grammar.add_symbol("e", true);
    grammar.add_symbol("f", true);

    // Добавляем нетерминалы
    grammar.add_symbol("S", false);
    grammar.add_symbol("A", false);
    grammar.add_symbol("B", false);
    grammar.add_symbol("C", false);

    grammar.set_start_symbol("S");

    // S → b|C|cCB
    const char* s1[] = { "b" };
    const char* s2[] = { "C" };
    const char* s3[] = { "c", "C", "B" };
    grammar.add_production("S", s1, 1);
    grammar.add_production("S", s2, 1);
    grammar.add_production("S", s3, 3);

    // A → e|Ab
    const char* a1[] = { "e" };
    const char* a2[] = { "A", "b" };
    grammar.add_production("A", a1, 1);
    grammar.add_production("A", a2, 2);

    // B → Bb|cB
    const char* b1[] = { "B", "b" };
    const char* b2[] = { "c", "B" };
    grammar.add_production("B", b1, 2);
    grammar.add_production("B", b2, 2);

    // C → cA|Bf|d
    const char* c1[] = { "c", "A" };
    const char* c2[] = { "B", "f" };
    const char* c3[] = { "d" };
    grammar.add_production("C", c1, 2);
    grammar.add_production("C", c2, 2);
    grammar.add_production("C", c3, 1);

    grammar.clean_grammar();
  
}

// Функция для тестирования грамматики 3
void test_grammar_3() {
    cout << "ТЕСТ ГРАММАТИКИ 3" << endl;

    Grammar grammar;

    // Добавляем терминалы
    grammar.add_symbol("a", true);
    grammar.add_symbol("b", true);
    grammar.add_symbol("c", true);

    // Добавляем нетерминалы
    grammar.add_symbol("S", false);
    grammar.add_symbol("A", false);
    grammar.add_symbol("B", false);
    grammar.add_symbol("C", false);
    grammar.add_symbol("D", false);
    grammar.add_symbol("E", false);

    grammar.set_start_symbol("S");

    // S → aABC|aE
    const char* s1[] = { "a", "A", "B", "C" };
    const char* s2[] = { "a", "E" };
    grammar.add_production("S", s1, 4);
    grammar.add_production("S", s2, 2);

    // A → SCD|c
    const char* a1[] = { "S", "C", "D" };
    const char* a2[] = { "c" };
    grammar.add_production("A", a1, 3);
    grammar.add_production("A", a2, 1);

    // B → bD|b
    const char* b1[] = { "b", "D" };
    const char* b2[] = { "b" };
    grammar.add_production("B", b1, 2);
    grammar.add_production("B", b2, 1);

    // C → aE
    const char* c1[] = { "a", "E" };
    grammar.add_production("C", c1, 2);

    // D → aD
    const char* d1[] = { "a", "D" };
    grammar.add_production("D", d1, 2);

    // E → aCE|a|AB
    const char* e1[] = { "a", "C", "E" };
    const char* e2[] = { "a" };
    const char* e3[] = { "A", "B" };
    grammar.add_production("E", e1, 3);
    grammar.add_production("E", e2, 1);
    grammar.add_production("E", e3, 2);

    grammar.clean_grammar();
}

int main() {
    setlocale(LC_ALL, "");

    //test_grammar_1();
    //test_grammar_2();
    test_grammar_3();

    return 0;
}