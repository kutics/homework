#include "simple_map.h"

Node::Node(string key, int val): key(key), val(val), next(nullptr) {}

simple_map::simple_map(): head(nullptr) {}

Node* simple_map::findd(string key) {
    Node* node = head;
    while (node->key != key) {
        node = node->next;
        if (node == nullptr) {
            break;
        }
    }
    return node;
}

void simple_map::add(string key, int val) {
    if (findd(key) != nullptr) {
        throw "key is already there";
    }
    Node* node = new Node(key, val);
    node->next = head;
    head = node;
}

int simple_map::get(string key) {
    if (findd(key) == nullptr) {
        throw "key not in map";
    }
    return findd(key)->val;
}

void simple_map::removee(string key) {
    if (findd(key) == nullptr) {
        throw "key not in map";
    }
    if (head->key == key) {
        Node* a = head;
        head = a->next;
        delete a;
        return;
    }
    Node* node = head;
    while (node->next->key != key) {
        node = node->next;
    }
    Node* x = node->next;
    node->next = node->next->next;
    delete x;
}

bool simple_map::emptyy() {
    if (head == nullptr) {
        return true;
    }
    return false;
}

int simple_map::sizee() {
    int cnt = 0;
    Node* node = head;
    while (node != nullptr) {
        cnt ++;
        node = node->next;
    }
    return cnt;
}

void simple_map::clearr() {
    while (head != nullptr) {
        Node* node = head->next;
        delete head;
        head = node;
    }
}

void simple_map::change(string key, int val) {
    if (findd(key) == nullptr) {
        throw "key not in map";
    }
    findd(key)->val = val;
}

bool simple_map::contains(string key) {
    return findd(key) != nullptr;
}

simple_map::~simple_map() {
    clearr();
}

