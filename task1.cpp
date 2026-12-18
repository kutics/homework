#include "task1.h"
Message::Message(const string& sender, const string& recipient, const string& text) {
    if (sender.empty()) {
        throw "sender is empty";
    }
    if (recipient.empty()) {
        throw "recipient is empty";
    }
    this->sender = sender;
    this->recipient = recipient;
    this->text = text;
}
const string& Message::get_sender() const {
    return sender;
}
const string& Message::get_recipient() const {
    return recipient;
}
const string& Message::get_text() const {
    return text;
}
User::User(const string& name) {
    if (name.empty()) {
        throw "name is empty";
    }
    this->name = name;
}
User::~User() {
    for (Message* i: inbox) {
        delete i;
    }
    for (Message* i: outbox) {
        delete i;
    }
}
void User::send_message(Message* message) {
    if (message == nullptr) {
        throw "message is null";
    }
    if (message->get_sender() != name) {
        throw "wrong sender";
    }
    outbox.push_back(message);
}
void User::receive(Message* message) {
    if (message == nullptr) {
        throw "message is null";
    }
    inbox.push_back(message);
}
vector<Message*> User::take_outbox() {
    vector<Message*> result = outbox;
    outbox.clear();
    return result;
}
const string& User::get_name() const {
    return name;
}
const vector<Message*>& User::get_inbox() const {
    return inbox;
}
int User::inbox_size() const {
    return inbox.size();
}
