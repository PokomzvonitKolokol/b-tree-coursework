#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int T = 3; 

struct BNode {
    vector<int> keys;
    vector<BNode*> children;
    bool is_leaf;

    BNode(bool leaf) {
        is_leaf = leaf;
    }
};

void split_child(BNode* parent, int child_idx) {
    BNode* child = parent->children[child_idx]; 
    BNode* new_child = new BNode(child->is_leaf);

    for (int i = T; i < 2 * T - 1; i++) {
        new_child->keys.push_back(child->keys[i]);
    }

    if (!child->is_leaf) {
        for (int i = T; i < 2 * T; i++) {
            new_child->children.push_back(child->children[i]);
        }
    }

    child->keys.resize(T - 1);
    if (!child->is_leaf) {     
        child->children.resize(T);
    } 

    int mid_key = child->keys[T - 1]; 
    parent->keys.insert(parent->keys.begin() + child_idx, mid_key);
    parent->children.insert(parent->children.begin() + child_idx + 1, new_child);
}

void insert_non_full(BNode* node, int key) { 
    int i = node->keys.size() - 1;

    if (node->is_leaf) { 
        node->keys.push_back(key);
        sort(node->keys.begin(), node->keys.end());
    } else {
        while (i >= 0 && key < node->keys[i]) {  
            i--;
        }
        i++;

        if (node->children[i]->keys.size() == 2 * T - 1) { 
            split_child(node, i);  
            if (key > node->keys[i]) {
                i++;
            }
        }
        insert_non_full(node->children[i], key);
    }
}

void b_insert(BNode*& root, int key) {
    if (root == nullptr) { 
        root = new BNode(true);
        root->keys.push_back(key);
        return;
    }
    if (root->keys.size() == 2 * T - 1) {
        BNode* new_root = new BNode(false);
        new_root->children.push_back(root);
        split_child(new_root, 0);
        root = new_root;
        insert_non_full(root, key);
    } else {
        insert_non_full(root, key);
    }
}

bool b_search(BNode* root, int key) {
    BNode* curr = root;
    while (curr != nullptr) {
        int i = 0;
        while (i < curr->keys.size() && key > curr->keys[i]) {
            i++;
        }
        if (i < curr->keys.size() && curr->keys[i] == key) { 
            return true;
        }
        if (curr->is_leaf) { 
            return false;
        }
        curr = curr->children[i];
    }
    return false;
}

struct BPNode {
    vector<int> keys;
    vector<int> values;       
    vector<BPNode*> children; 
    BPNode* next;             
    bool is_leaf;

    BPNode(bool leaf) {
        is_leaf = leaf;
        next = nullptr;
    }
};

void split_bp_leaf(BPNode* parent, int child_idx, BPNode* leaf) {
    BPNode* new_leaf = new BPNode(true);

    for (int i = T - 1; i < leaf->keys.size(); i++) {
        new_leaf->keys.push_back(leaf->keys[i]);
        new_leaf->values.push_back(leaf->values[i]);
    }

    new_leaf->next = leaf->next;
    leaf->next = new_leaf;

    leaf->keys.resize(T - 1);
    leaf->values.resize(T - 1);

    int up_key = new_leaf->keys[0];

    if (parent == nullptr) {
        BPNode* new_root = new BPNode(false);
        new_root->keys.push_back(up_key);
        new_root->children.push_back(leaf);
        new_root->children.push_back(new_leaf);
    } else {
        parent->keys.insert(parent->keys.begin() + child_idx, up_key);
        parent->children.insert(parent->children.begin() + child_idx + 1, new_leaf);
    }
}

void bp_insert_recursive(BPNode*& root, BPNode* node, int key, int value, BPNode* parent, int child_idx) {
    if (node->is_leaf) {
        int i = 0;
        while (i < node->keys.size() && node->keys[i] < key) {
            i++;
        }
        node->keys.insert(node->keys.begin() + i, key);
        node->values.insert(node->values.begin() + i, value);

        if (node->keys.size() == 2 * T - 1) {
            split_bp_leaf(parent, child_idx, node);
        }
    } else {
        int i = 0;
        while (i < node->keys.size() && key >= node->keys[i]) {
            i++;
        }

        if (node->children[i]->keys.size() == 2 * T - 1) {
            split_bp_leaf(node, i, node->children[i]);
            if (key >= node->keys[i]) {
                i++;
            }
        }
        bp_insert_recursive(root, node->children[i], key, value, node, i);
    }
}

void bp_insert(BPNode*& root, int key, int value) {
    if (root == nullptr) {
        root = new BPNode(true);
        root->keys.push_back(key);
        root->values.push_back(value);
        return;
    }
    bp_insert_recursive(root, root, key, value, nullptr, 0);
}

int* bp_search(BPNode* root, int key) {
    BPNode* curr = root;

    while (!curr->is_leaf) {
        int i = 0;
        while (i < curr->keys.size() && key >= curr->keys[i]) {
            i++;
        }
        curr = curr->children[i];
    }

    for (int i = 0; i < curr->keys.size(); i++) {
        if (curr->keys[i] == key) {
            return &curr->values[i];
        }
    }
    return nullptr;
}

int main() {
    cout << "Тестирование B-дерева и B+-дерева" << endl;

    BNode* b_root = nullptr;
    BPNode* bp_root = nullptr;

    cout << "Вставляем ключи: 10, 20, 5, 15" << endl;
    b_insert(b_root, 10);  bp_insert(bp_root, 10, 100);
    b_insert(b_root, 20);  bp_insert(bp_root, 20, 200);
    b_insert(b_root, 5);   bp_insert(bp_root, 5, 50);
    b_insert(b_root, 15);  bp_insert(bp_root, 15, 150);

    if (b_search(b_root, 15) && *bp_search(bp_root, 15) == 150) {
        cout << "Базовая вставка и поиск работают" << endl;
    } else {
        cout << "Ошибка в базовой вставке" << endl;
    }

    cout << "Добавляем 25, 30 (вызываем расщепление узла)" << endl;
    b_insert(b_root, 25);  bp_insert(bp_root, 25, 250);
    b_insert(b_root, 30);  bp_insert(bp_root, 30, 300);

    if (b_search(b_root, 30) && *bp_search(bp_root, 30) == 300) {
        cout << "Расщепление узлов работает корректно" << endl;
    } else {
        cout << "Ошибка при расщеплении" << endl;
    }

    cout << "Ищем элемент 99, которого нет в дереве" << endl;
    if (!b_search(b_root, 99) && bp_search(bp_root, 99) == nullptr) {
        cout << "Корректно возвращает 'не найдено'" << endl;
    } else {
        cout << "Ошибка поиска отсутствующего элемента" << endl;
    }

    cout << "Все тесты успешно завершены" << endl;
    return 0;
}