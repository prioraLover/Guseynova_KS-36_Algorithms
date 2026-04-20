#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>
#include <fstream>
using namespace std;

// узел AVL дерева
struct AVLNode {
    int val;                                    // значение которое хранится в узле
    int h = 1;                                  // высота поддерева от этого узла
    AVLNode* left  = nullptr;                   // указатель на левого потомка
    AVLNode* right = nullptr;                   // указатель на правого потомка
    AVLNode(int v) : val(v) {}                  // конструктор: создаём узел с нужным значением
};

// возвращает высоту узла
int height(AVLNode* n) {
    return n ? n->h : 0;                        // если узел пустой — высота 0, иначе берём из поля h
}

// считает баланс узла — разница высот правого и левого поддерева
int bf(AVLNode* n) {
    return height(n->right) - height(n->left);  // положительное = правое выше, отрицательное = левое выше
}

// возвращает большее из двух чисел
int max2(int a, int b) {
    return a > b ? a : b;                       // если a больше — вернуть a, иначе b
}

// пересчитывает высоту узла после изменений
void update(AVLNode* n) {
    n->h = 1 + max2(height(n->left), height(n->right)); // высота = 1 + максимум из высот потомков
}

// поворот влево вокруг узла x — выравнивает дерево когда правая сторона перевешивает
AVLNode* rotL(AVLNode* x) {
    AVLNode* y = x->right;                      // y станет новым корнем на месте x
    x->right = y->left;                         // левое поддерево y переходит в правое поддерево x
    y->left  = x;                               // x становится левым потомком y
    update(x);                                  // пересчитываем высоту x — он теперь ниже
    update(y);                                  // пересчитываем высоту y — он теперь корень
    return y;                                   // возвращаем новый корень
}

// поворот вправо вокруг узла y — выравнивает дерево когда левая сторона перевешивает
AVLNode* rotR(AVLNode* y) {
    AVLNode* x = y->left;                       // x станет новым корнем на месте y
    y->left  = x->right;                        // правое поддерево x переходит в левое поддерево y
    x->right = y;                               // y становится правым потомком x
    update(y);                                  // пересчитываем высоту y
    update(x);                                  // пересчитываем высоту x
    return x;                                   // возвращаем новый корень
}

// проверяет и исправляет баланс узла если он нарушен
AVLNode* fix(AVLNode* n) {
    update(n);                                  // сначала пересчитываем высоту
    if (bf(n) == 2) {                           // правое поддерево перевешивает на 2
        if (bf(n->right) < 0) n->right = rotR(n->right); // сначала поворот вправо если нужно
        return rotL(n);                         // потом поворот влево
    }
    if (bf(n) == -2) {                          // левое поддерево перевешивает на 2
        if (bf(n->left) > 0) n->left = rotL(n->left);    // сначала поворот влево если нужно
        return rotR(n);                         // потом поворот вправо
    }
    return n;                                   // баланс не нарушен — ничего не меняем
}

// вставляет значение v в поддерево n и возвращает новый корень
AVLNode* insertAVL(AVLNode* n, int v) {
    if (!n) return new AVLNode(v);              // нашли пустое место — создаём новый узел
    if (v < n->val) n->left  = insertAVL(n->left,  v); // v меньше — идём влево
    else            n->right = insertAVL(n->right, v); // v больше — идём вправо
    return fix(n);                              // после вставки проверяем и правим баланс
}

// находит узел с минимальным значением в поддереве
AVLNode* minNode(AVLNode* n) {
    while (n->left) n = n->left;               // идём всегда влево пока есть куда
    return n;                                  // самый левый узел и есть минимальный
}

// удаляет значение v из поддерева n и возвращает новый корень
AVLNode* deleteAVL(AVLNode* n, int v) {
    if (!n) return nullptr;                    // узел не найден — возвращаем пустоту
    if      (v < n->val) n->left  = deleteAVL(n->left,  v); // v меньше — ищем влево
    else if (v > n->val) n->right = deleteAVL(n->right, v); // v больше — ищем вправо
    else {                                     // нашли узел который надо удалить
        if (!n->left)  { auto r = n->right; delete n; return r; } // нет левого — заменяем правым
        if (!n->right) { auto l = n->left;  delete n; return l; } // нет правого — заменяем левым
        AVLNode* m = minNode(n->right);        // есть оба потомка — находим минимум в правом поддереве
        n->val   = m->val;                     // копируем значение минимума в текущий узел
        n->right = deleteAVL(n->right, m->val); // удаляем минимум из правого поддерева
    }
    return fix(n);                             // проверяем и правим баланс после удаления
}

// обёртка для удобной работы с AVL деревом
struct AVL {
    AVLNode* root = nullptr;                   // корень дерева, изначально дерево пустое
    void insert(int v) { root = insertAVL(root, v); } // вставка через рекурсивную функцию
    void remove(int v) { root = deleteAVL(root, v); } // удаление через рекурсивную функцию
    bool search(int v) {                       // ищет значение v и возвращает true если нашло
        AVLNode* cur = root;                   // начинаем с корня
        while (cur) {                          // идём пока не упрёмся в пустое место
            if      (v == cur->val) return true;       // нашли — возвращаем true
            else if (v <  cur->val) cur = cur->left;   // меньше — идём влево
            else                    cur = cur->right;  // больше — идём вправо
        }
        return false;                          // дошли до конца и не нашли
    }
};

mt19937 treap_rng(random_device{}());          // генератор случайных чисел для приоритетов дерева

// узел декартового дерева
struct TreapNode {
    int key;                                   // ключ — само значение которое мы храним
    int priority;                              // приоритет — случайное число для балансировки
    TreapNode* left  = nullptr;                // указатель на левого потомка
    TreapNode* right = nullptr;                // указатель на правого потомка
    TreapNode(int k) : key(k), priority(treap_rng()) {} // при создании сразу задаём случайный приоритет
};

// разрезает дерево t на два по значению x: в L всё <= x, в R всё > x
void split(TreapNode* t, int x, TreapNode*& L, TreapNode*& R) {
    if (!t) {                                  // дошли до пустого места
        L = R = nullptr;                       // оба результата пустые
        return;                                // выходим
    }
    if (t->key <= x) {                         // ключ текущего узла <= границе — он идёт в левый результат
        split(t->right, x, t->right, R);       // правую часть ещё нужно разрезать
        L = t;                                 // текущий узел отходит в левый результат
    } else {                                   // ключ текущего узла > границы — он идёт в правый результат
        split(t->left, x, L, t->left);         // левую часть ещё нужно разрезать
        R = t;                                 // текущий узел отходит в правый результат
    }
}

// склеивает два дерева L и R в одно и возвращает новый корень
TreapNode* merge(TreapNode* L, TreapNode* R) {
    if (!L) return R;                          // левое дерево пустое — возвращаем правое
    if (!R) return L;                          // правое дерево пустое — возвращаем левое
    if (L->priority > R->priority) {           // приоритет левого корня больше
        L->right = merge(L->right, R);         // склеиваем правую часть L с деревом R
        return L;                              // левый корень становится корнем результата
    } else {                                   // приоритет правого корня больше
        R->left = merge(L, R->left);           // склеиваем L с левой частью R
        return R;                              // правый корень становится корнем результата
    }
}

// обёртка для удобной работы с декартовым деревом
struct Treap {
    TreapNode* root = nullptr;                 // корень дерева, изначально дерево пустое
    void insert(int x) {                       // вставляет значение x в дерево
        TreapNode* L;                          // левая часть после разреза
        TreapNode* R;                          // правая часть после разреза
        split(root, x, L, R);                  // разрезаем дерево по значению x
        TreapNode* m = new TreapNode(x);       // создаём новый узел
        root = merge(merge(L, m), R);          // склеиваем: левая + новый + правая
    }
    void remove(int x) {                       // удаляет значение x из дерева
        TreapNode* L;                          // всё что меньше x
        TreapNode* M;                          // ровно узел со значением x
        TreapNode* R;                          // всё что больше x
        split(root, x - 1, L, M);             // отрезаем всё меньше x в левую часть
        split(M, x, M, R);                    // из оставшегося вырезаем ровно узел x
        delete M;                             // удаляем найденный узел из памяти
        root = merge(L, R);                   // склеиваем левую и правую части без удалённого
    }
    bool search(int x) {                      // ищет значение x и возвращает true если нашло
        TreapNode* cur = root;                // начинаем с корня
        while (cur) {                         // идём пока не упрёмся в пустое место
            if      (cur->key == x) return true;      // нашли
            else if (x < cur->key)  cur = cur->left;  // меньше — влево
            else                    cur = cur->right; // больше — вправо
        }
        return false;                         // не нашли
    }
};

// считает максимальную глубину декартового дерева — длину самой длинной ветки
int maxDepth(TreapNode* node) {
    if (!node) return 0;                      // пустой узел — глубина 0
    return 1 + max(maxDepth(node->left), maxDepth(node->right)); // 1 + максимум из двух веток
}

// считает максимальную глубину AVL дерева — длину самой длинной ветки
int maxDepth(AVLNode* node) {
    if (!node) return 0;                      // пустой узел — глубина 0
    return 1 + max(maxDepth(node->left), maxDepth(node->right)); // 1 + максимум из двух веток
}

// собирает глубины всех листьев декартового дерева в вектор
void collectLeafDepths(TreapNode* node, int depth, vector<int>& depths) {
    if (!node) return;                        // пустой узел — ничего не делаем
    if (!node->left && !node->right) {        // нет ни левого ни правого потомка — это лист
        depths.push_back(depth);              // сохраняем глубину этого листа
        return;                               // выходим
    }
    collectLeafDepths(node->left,  depth + 1, depths); // идём в левую ветку глубже на 1
    collectLeafDepths(node->right, depth + 1, depths); // идём в правую ветку глубже на 1
}

// собирает глубины всех листьев AVL дерева в вектор
void collectLeafDepths(AVLNode* node, int depth, vector<int>& depths) {
    if (!node) return;                        // пустой узел — выходим
    if (!node->left && !node->right) {        // нашли лист
        depths.push_back(depth);              // сохраняем его глубину
        return;                               // выходим
    }
    collectLeafDepths(node->left,  depth + 1, depths); // идём влево глубже на 1
    collectLeafDepths(node->right, depth + 1, depths); // идём вправо глубже на 1
}

// главная функция — запускает все тесты и записывает результаты в файл
int main() {
    mt19937 rng(random_device{}());           // генератор случайных чисел для тестовых данных

    ofstream fout("results.csv");             // открываем файл для записи результатов
    fout << "n,repeat,"                       // размер дерева и номер повторения
         << "treap_insert_us,avl_insert_us,"  // время вставки в микросекундах
         << "treap_delete_us,avl_delete_us,"  // время удаления в микросекундах
         << "treap_search_us,avl_search_us,"  // время поиска в микросекундах
         << "treap_maxdepth,avl_maxdepth,"    // максимальная глубина после заполнения
         << "treap_leafdepths,avl_leafdepths\n"; // глубины всех листьев после заполнения

    for (int i = 10; i <= 18; i++) {          // перебираем размеры от 2^10 до 2^18
        int N = 1 << i;                       // N = 2^i — сдвиг битов равен умножению на 2

        for (int rep = 0; rep < 50; rep++) {  // 50 повторений для каждого N

            vector<int> data(N);              // массив на N элементов
            for (int j = 0; j < N; j++)       // заполняем случайными числами
                data[j] = rng() % (1 << 21); // случайное число от 0 до 2 миллионов

            Treap treap;                      // создаём пустое декартово дерево
            AVL   avl;                        // создаём пустое AVL дерево
            for (int v : data) treap.insert(v); // вставляем N значений в декартово дерево
            for (int v : data) avl.insert(v);   // вставляем N значений в AVL дерево

            int treap_md = maxDepth(treap.root); // глубина декартового дерева сразу после заполнения
            int avl_md   = maxDepth(avl.root);   // глубина AVL дерева сразу после заполнения

            vector<int> treap_ld, avl_ld;        // пустые векторы для глубин листьев
            collectLeafDepths(treap.root, 1, treap_ld); // собираем глубины листьев декартового дерева
            collectLeafDepths(avl.root,   1, avl_ld);   // собираем глубины листьев AVL дерева

            vector<int> ops(1000);               // массив из 1000 ключей для вставки и удаления
            for (auto& k : ops) k = rng() % (1 << 21); // каждый ключ — случайное число

            auto t0 = chrono::high_resolution_clock::now(); // запоминаем время начала
            for (int k : ops) treap.insert(k);              // 1000 вставок в декартово дерево
            auto t1 = chrono::high_resolution_clock::now(); // запоминаем время конца
            double treap_ins = chrono::duration<double, micro>(t1 - t0).count() / 1000.0; // среднее время одной вставки

            t0 = chrono::high_resolution_clock::now();      // запоминаем время начала
            for (int k : ops) avl.insert(k);                // 1000 вставок в AVL дерево
            t1 = chrono::high_resolution_clock::now();      // запоминаем время конца
            double avl_ins = chrono::duration<double, micro>(t1 - t0).count() / 1000.0; // среднее время одной вставки

            t0 = chrono::high_resolution_clock::now();      // запоминаем время начала
            for (int k : ops) treap.remove(k);              // 1000 удалений из декартового дерева
            t1 = chrono::high_resolution_clock::now();      // запоминаем время конца
            double treap_del = chrono::duration<double, micro>(t1 - t0).count() / 1000.0; // среднее время одного удаления

            t0 = chrono::high_resolution_clock::now();      // запоминаем время начала
            for (int k : ops) avl.remove(k);                // 1000 удалений из AVL дерева
            t1 = chrono::high_resolution_clock::now();      // запоминаем время конца
            double avl_del = chrono::duration<double, micro>(t1 - t0).count() / 1000.0; // среднее время одного удаления

            vector<int> search_keys(1000);       // отдельные ключи для поиска
            for (auto& k : search_keys) k = rng() % (1 << 21); // каждый ключ — случайное число

            t0 = chrono::high_resolution_clock::now();      // запоминаем время начала
            for (int k : search_keys) treap.search(k);      // 1000 поисков в декартовом дереве
            t1 = chrono::high_resolution_clock::now();      // запоминаем время конца
            double treap_srch = chrono::duration<double, micro>(t1 - t0).count() / 1000.0; // среднее время одного поиска

            t0 = chrono::high_resolution_clock::now();      // запоминаем время начала
            for (int k : search_keys) avl.search(k);        // 1000 поисков в AVL дереве
            t1 = chrono::high_resolution_clock::now();      // запоминаем время конца
            double avl_srch = chrono::duration<double, micro>(t1 - t0).count() / 1000.0; // среднее время одного поиска

            string treap_ld_str, avl_ld_str;     // строки для записи глубин листьев в файл
            for (int d : treap_ld) treap_ld_str += to_string(d) + " "; // склеиваем числа через пробел
            for (int d : avl_ld)   avl_ld_str   += to_string(d) + " "; // склеиваем числа через пробел

            fout << N          << ","             // размер дерева
                 << rep        << ","             // номер повторения
                 << treap_ins  << "," << avl_ins  << ","  // время вставки
                 << treap_del  << "," << avl_del  << ","  // время удаления
                 << treap_srch << "," << avl_srch << ","  // время поиска
                 << treap_md   << "," << avl_md   << ","  // максимальная глубина
                 << "\"" << treap_ld_str << "\","          // глубины листьев декартового дерева
                 << "\"" << avl_ld_str   << "\"\n";        // глубины листьев AVL дерева

            cout << "N=" << N << " rep=" << rep << " done\n"; // выводим прогресс в консоль
        }
    }

    cout << "All done! Results saved to results.csv\n"; // сообщаем об окончании
    return 0;                                 // программа завершилась успешно
}