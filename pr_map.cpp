#include "pr_map.h"

Node::Node(string key, int val): key(key), val(val), left(nullptr), right(nullptr) {}

Bucket::Bucket(): head(nullptr), cnt(0), fl(false) {}

int pr_map::hash(string key, int n) {
    int h = 0;
    for (char c: key) {
        h = h * 31 + c;
    }
    return h % n;
}

Node* pr_map::find(string key) {
    Bucket& a = buc[hash(key, bucket_count)];
    Node* c = a.head;
    while (c != nullptr && c->key != key) {
        if (a.fl && key < c->key) {
            c = c->left;
        } else {
            c = c->right;
        }
    }
    return c;
}

Node* pr_map::add_tree(Node* root, Node* node) {
    if (root == nullptr) {
        return node;
    }
    if (node->key < root->key) {
        root->left = add_tree(root->left, node);
    } else {
        root->right = add_tree(root->right, node);
    }
    return root;
}

void pr_map::tree_list(Node* root, Node*& list) {
    if (root == nullptr) {
        return;
    }
    Node* left = root->left;
    Node* right = root->right;
    tree_list(left, list);
    tree_list(right, list);
    root->left = nullptr;
    root->right = list;
    list = root;
}

void pr_map::make_list(Bucket& b) {
    Node* list = nullptr;
    tree_list(b.head, list);
    b.head = list;
    b.fl = false;
}

void pr_map::make_tree(Bucket& b) {
    Node* c = b.head;
    b.head = nullptr;
    while (c != nullptr) {
        Node* next = c->right;
        c->right = nullptr;
        b.head = add_tree(b.head, c);
        c = next;
    }
    b.fl = true;
}

Node* pr_map::remove_tree(Node* root, string key) {
    if (key < root->key) {
        root->left = remove_tree(root->left, key);
    } else if (key > root->key) {
        root->right = remove_tree(root->right, key);
    } else if (root->left == nullptr || root->right == nullptr) {
        Node* c = root->left;
        if (c == nullptr) {
            c = root->right;
        }
        delete root;
        return c;
    } else {
        Node* mn = root->right;
        while (mn->left != nullptr)  {
            mn = mn->left;
        }
        root->key = mn->key;
        root->val = mn->val;
        root->right = remove_tree(root->right, mn->key);
    }
    return root;
}

void pr_map::rehash() {
    int cnt = bucket_count * 2;
    Bucket* buc2 = new Bucket[cnt];
    for (int i = 0; i < bucket_count; i ++) {
        if (buc[i].fl) make_list(buc[i]);
        Node* c = buc[i].head;
        while (c != nullptr) {
            Node* next = c->right;
            Bucket& b = buc2[hash(c->key, cnt)];
            c->right = b.head;
            b.head = c;
            b.cnt++;
            c = next;
        }
    }
    delete[] buc;
    buc = buc2;
    bucket_count = cnt;
    for (int i = 0; i < bucket_count; i ++) {
        if (buc[i].cnt > 8) {
            make_tree(buc[i]);
        }
    }
}

pr_map::pr_map(): buc(new Bucket[8]), bucket_count(8), total(0) {}

pr_map::~pr_map() {
    clear();
    delete[] buc;
}

bool pr_map::contains(string key) {
    return find(key) != nullptr;
}

int pr_map::size() {
    return total;
}

double pr_map::loadFactor() {
    double l = total;
    l = l / bucket_count;
    return l;
}

void pr_map::add(string key, int value) {
    if (find(key) != nullptr) {
        throw "key is already there";
    }
    Bucket& b = buc[hash(key, bucket_count)];
    Node* node = new Node(key, value);
    if (b.fl) {
        b.head = add_tree(b.head, node);
    } else {
        node->right = b.head;
        b.head = node;
    }
    b.cnt ++;
    total ++;
    if (loadFactor() > 1.0) {
        rehash();
    } else if (!b.fl && b.cnt > 8) {
        make_tree(b);
    }
}

int pr_map::get(string key) {
    Node* node = find(key);
    if (node == nullptr) {
        throw "key not in map";
    }
    return node->val;
}

void pr_map::change(string key, int value) {
    Node* node = find(key);
    if (node == nullptr) {
        throw "key not in map";
    }
    node->val = value;
}

void pr_map::remove(string key) {
    if (find(key) == nullptr) {
        throw "key not in map";
    }
    Bucket& b = buc[hash(key, bucket_count)];
    if (b.fl) {
        b.head = remove_tree(b.head, key);
    } else {
        Node* pr = nullptr;
        Node* c = b.head;
        while (c->key != key) {
            pr = c;
            c = c->right;
        }
        if (pr == nullptr) {
            b.head = c->right;
        } else {
            pr->right = c->right;
        }
        delete c;
    }
    b.cnt--;
    total--;
    if (b.fl && b.cnt < 6) {
        make_list(b);
    }
}

void pr_map::clear() {
    for (int i = 0; i < bucket_count; i ++) {
        if (buc[i].fl) {
            make_list(buc[i]);
        }
        while (buc[i].head != nullptr) {
            Node* next = buc[i].head->right;
            delete buc[i].head;
            buc[i].head = next;
        }
        buc[i].cnt = 0;
    }
    total = 0;
}
