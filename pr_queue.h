#pragma once
#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int val;
    int pr;
    Node* next;
    Node(int val, int pr);
};

class PriorityQueue {
public:
    Node* head;
    PriorityQueue();
    ~PriorityQueue();
    void push(int val, int pr);
    int top();
    void pop();
    int get();
    void mergee(PriorityQueue& q);
};
