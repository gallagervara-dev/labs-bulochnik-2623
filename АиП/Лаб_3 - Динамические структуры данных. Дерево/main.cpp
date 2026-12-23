#include <iostream>
#include <string>
#ifdef _WIN32
extern "C" int __stdcall SetConsoleCP(unsigned int);
extern "C" int __stdcall SetConsoleOutputCP(unsigned int);
#endif
using namespace std;

// Лаб_3. Бинарное дерево (вариант 5):
// в узлах слова (ключ - целое число). Найти поддерево максимальной высоты,
// а в нём — слово минимальной длины.

struct Node {
    int key;
    string word;
    Node* left;
    Node* right;
};

Node* insert(Node* root, int key, const string& word) {
    if (!root) return new Node{key, word, nullptr, nullptr};
    if (key < root->key) root->left = insert(root->left, key, word);
    else root->right = insert(root->right, key, word);
    return root;
}

int height(Node* root) {
    if (!root) return 0;
    int hl = height(root->left);
    int hr = height(root->right);
    return 1 + (hl > hr ? hl : hr);
}

void findShortestWord(Node* root, string& best) {
    if (!root) return;
    if (best.empty() || root->word.size() < best.size()) {
        best = root->word;
    }
    findShortestWord(root->left, best);
    findShortestWord(root->right, best);
}

void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    Node* root = nullptr;
    root = insert(root, 50, "algorithm");
    root = insert(root, 30, "pointer");
    root = insert(root, 70, "tree");
    root = insert(root, 20, "stack");
    root = insert(root, 10, "io");
    root = insert(root, 40, "memory");

    int hL = height(root->left);
    int hR = height(root->right);
    Node* maxSub = (hL >= hR) ? root->left : root->right;
    cout << "Высота левого поддерева: " << hL << ", правого: " << hR << "\n";

    string shortest;
    findShortestWord(maxSub, shortest);
    cout << "Самое короткое слово в самом глубоком поддереве: \"" << shortest << "\"\n";

    freeTree(root);
    return 0;
}
