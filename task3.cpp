#include "task3.h"
MessageService::~MessageService() {
    for (Message* i: message_queue) {
        delete i;
    }
}
void MessageService::add_user(User* user) {
    if (user == nullptr) {
        throw "user is null";
    }
    if (users.count(user->get_name()) > 0) {
        throw "the user is already there";
    }
    users[user->get_name()] = user;
}
void MessageService::enqueue(Message* message) {
    if (message == nullptr) {
        throw "message is null";
    }
    message_queue.push_back(message);
}
void MessageService::collect_messages() {
    for (pair<const string, User*> i: users) {
        for (Message* message : i.second->take_outbox()) {
            message_queue.push_back(message);
        }
    }
}
int MessageService::pending_count() const {
    return message_queue.size();
}
double MessageService::total_cost() const {
    double sum = 0;
    for (Message* message : message_queue) {
        sum += message->cost();
    }
    return sum;
}
void MessageService::deliver_next() {
    if (message_queue.empty()) {
        throw "queue is empty";
    }
    Message* message = message_queue.front();
    if (users.count(message->get_recipient()) == 0) {
        throw "recipient not found";
    }
    users[message->get_recipient()]->receive(message);
    message_queue.pop_front();
}
