#pragma once
#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    string key;
    int val;
    Node* next;
    Node(string key, int val);
};

class simple_map {
public:
    Node* head;
    int cnt;
    simple_map();
    Node* findd(string key);
    void add(string key, int val);
    int get(string key);
    void removee(string key);
    bool emptyy();
    int sizee();
    void clearr();
    void change(string key, int val);
    bool contains(string key);
    ~simple_map();
};
