#pragma once
#include "task1.h"
using namespace std;
class Email: public Message {
public:
    Email(const string& sender, const string& recipient, const string& text, const string& subject);
    string type() const override;
    double cost() const override;
    string preview() const;
    const string& get_subject() const;
private:
    string subject;
};
class Letter: public Message {
public:
    Letter(const string& sender, const string& recipient, const string& text, const string& address);
    string type() const override;
    double cost() const override;
    const string& get_address() const;
private:
    string address;
};
