#include "task2.h"
Email::Email(const string& sender, const string& recipient, const string& text, const string& subject)
    : Message(sender, recipient, text) {
    if (subject.empty()) {
        throw "subject is empty";
    }
    this->subject = subject;
}
string Email::type() const {
    return "email";
}
double Email::cost() const {
    return 1.0 + 0.01 * get_text().size();
}
string Email::preview() const {
    return subject + " " + get_text().substr(0, 20) + "...";
}
const string& Email::get_subject() const {
    return subject;
}
Letter::Letter(const string& sender, const string& recipient, const string& text, const string& address)
    : Message(sender, recipient, text) {
    if (address.size() != 6) {
        throw "address length is not 6";
    }
    for (char c: address) {
        if (c < '0' || c > '9') {
            throw "the address has symbols, not numbers";
        }
    }
    this->address = address;
}
string Letter::type() const {
    return "letter";
}
double Letter::cost() const {
    return 10.0 + 0.05 * get_text().size();
}
const string& Letter::get_address() const {
    return address;
}
