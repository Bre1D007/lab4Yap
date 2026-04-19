#include <fstream>
#include <iostream>

using namespace std;

// структура узла дерева поиска
struct Tree {
    int value;          // значение узла
    Tree* lbranch;      // указатель на левого потомка
    Tree* rbranch;      // указатель на правого потомка

    // конструктор инициализирует узел значением и нулевыми указателями
    Tree(int val) : value(val), lbranch(nullptr), rbranch(nullptr) {}
};

// рекурсивная вставка элемента в дерево поиска
// если значение больше корня - вправо иначе влево
Tree* insertNode(Tree* root, int val) {
    if (root == nullptr) return new Tree(val);
    if (val > root->value)
        root->rbranch = insertNode(root->rbranch, val);
    else
        root->lbranch = insertNode(root->lbranch, val);
    return root;
}

// построение дерева из файла input.txt
// числа читаются через пробел в одной строке
Tree* buildTree() {
    Tree* root = nullptr;
    ifstream infile("input.txt");
    if (!infile.is_open()) {
        cout << "err cannot open input.txt" << endl;
        return nullptr;
    }
    int temp;
    cout << "Input: ";
    while (infile >> temp) {
        cout << temp << " ";
        root = insertNode(root, temp);
    }
    cout << '\n';
    infile.close();
    return root;
}

// рекурсивное отражение дерева: меняем местами левого и правого потомков
// затем рекурсивно обрабатываем оба поддерева
void mirrorTree(Tree* root) {
    if (root == nullptr) return;
    Tree* temp = root->lbranch;
    root->lbranch = root->rbranch;
    root->rbranch = temp;
    mirrorTree(root->lbranch);
    mirrorTree(root->rbranch);
}

// прямой обход дерева (корень-левый-правый)
// запись в файл и вывод на экран через пробел
// флаг first нужен чтобы не ставить пробел перед первым элементом
void preorderTraversal(Tree* root, ofstream& out, bool& first) {
    if (root == nullptr) return;
    if (!first) {
        out << " ";
        cout << " ";
    }
    out << root->value;
    cout << root->value;
    first = false;
    preorderTraversal(root->lbranch, out, first);
    preorderTraversal(root->rbranch, out, first);
}

// сохранение результата прямого обхода в файл output.txt
void saveResult(Tree* root) {
    ofstream outfile("output.txt");
    bool first = true;
    cout << "Output: ";
    preorderTraversal(root, outfile, first);
    outfile.close();
    cout << "\nfile saved" << endl;
}

// рекурсивное удаление всего дерева освобождение памяти
void deleteTree(Tree* root) {
    if (root == nullptr) return;
    deleteTree(root->lbranch);
    deleteTree(root->rbranch);
    delete root;
}

// основная функция программы
// строит дерево отражает его сохраняет результат и очищает память
int main() {
    Tree* tree = buildTree();
    if (tree == nullptr) {
        cout << "tree is empty - check input.txt if necessary" << endl;
        return 0;
    }

    mirrorTree(tree);       // применяем процедуру отражения
    saveResult(tree);       // сохраняем результат прямого обхода
    deleteTree(tree);       // освобождаем память

    cout << "ok" << endl;
    return 0;
}