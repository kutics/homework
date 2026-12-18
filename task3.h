#pragma once
#include "task2.h"
using namespace std;
class MessageService {
public:
    ~MessageService();
    void add_user(User* user);
    void enqueue(Message* message);
    void collect_messages();
    int pending_count() const;
    double total_cost() const;
    void deliver_next();
private:
    deque<Message*> message_queue;
    map<string, User*> users;
};
