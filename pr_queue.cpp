#include "pr_queue.h"

Node::Node(int val, int pr): val(val), pr(pr), next(nullptr) {}

PriorityQueue::PriorityQueue(): head(nullptr) {}

PriorityQueue::~PriorityQueue() {
    while (head != nullptr) {
        pop();
    }
}

void PriorityQueue::push(int val, int pr) {
    Node* node = new Node(val, pr);
    if (head == nullptr || pr > head->pr) {
        node->next = head;
        head = node;
        return;
    }
    Node* ind = head;
    while (ind->next != nullptr && ind->next->pr >= pr) {
        ind = ind->next;
    }
    node->next = ind->next;
    ind->next = node;
}

int PriorityQueue::top() {
    if (head == nullptr) {
        throw "queue is empty";
    }
    return head->val;
}

void PriorityQueue::pop() {
    if (head == nullptr) {
        throw "queue is empty";
    }
    Node* node = head;
    head = head->next;
    delete node;
}

int PriorityQueue::get() {
    int x = top();
    pop();
    return x;
}

void PriorityQueue::mergee(PriorityQueue& q) {
    if (q.head == nullptr) {
        throw "queue is empty";
    }
    Node* node = q.head;
    while (node != nullptr) {
        push(node->val, node->pr);
        node = node->next;
    }
}

int main() {}
