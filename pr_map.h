#pragma once
#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    string key;
    int val;
    Node* left;
    Node* right;
    Node(string key, int val);
};
class Bucket {
public:
    Node* head;
    int cnt;
    bool fl;
    Bucket();
};

class pr_map {
public:
    Bucket* buc;
    int bucket_count;
    int total;
    int hash(string key, int n);
    Node* find(string key);
    Node* add_tree(Node* root, Node* node);
    void tree_list(Node* root, Node*& list);
    void make_list(Bucket& b);
    void make_tree(Bucket& b);
    Node* remove_tree(Node* root, string key);
    void rehash();
    pr_map();
    ~pr_map();
    bool contains(string key);
    int size();
    double loadFactor();
    void add(string key, int value);
    int get(string key);
    void change(string key, int value);
    void remove(string key);
    void clear();
};
