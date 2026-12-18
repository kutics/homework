#pragma once
#include <bits/stdc++.h>
using namespace std;
class Message {
public:
    Message(const string& sender, const string& recipient, const string& text);
    virtual ~Message() = default;
    virtual string type() const = 0;
    virtual double cost() const = 0;
    const string& get_sender() const;
    const string& get_recipient() const;
    const string& get_text() const;
private:
    string sender;
    string recipient;
    string text;
};
class User {
public:
    User(const string& name);
    ~User();
    void send_message(Message* message);
    void receive(Message* message);
    vector<Message*> take_outbox();
    const string& get_name() const;
    const vector<Message*>& get_inbox() const;
    int inbox_size() const;
private:
    string name;
    vector<Message*> inbox;
    vector<Message*> outbox;
};
