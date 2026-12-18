#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "task1.h"
class SimpleMessage : public Message {
public:
    SimpleMessage(const string& s, const string& r, const string& t) : Message(s, r, t) {}
    string type() const override { return "simple"; }
    double cost() const override { return 5.0; }
};
TEST_CASE("Message: поля после создания") {
    SimpleMessage m("a", "b", "c");
    CHECK_EQ(m.get_sender(), "a");
    CHECK_EQ(m.get_recipient(), "b");
    CHECK_EQ(m.get_text(), "c");
    CHECK_EQ(m.type(), "simple");
}
TEST_CASE("Message: пустой отправитель") {
    bool thrown = false;
    try {
        SimpleMessage m("", "b", "c");
    } catch (const char* error_message) {
        thrown = true;
    }
    CHECK(thrown);
}
TEST_CASE("User: получение сообщения") {
    User u("b");
    u.receive(new SimpleMessage("a", "b", "c"));
    CHECK_EQ(u.inbox_size(), 1);
}
TEST_CASE("User: получение nullptr") {
    User u("b");
    bool thrown = false;
    try {
        u.receive(nullptr);
    } catch (const char* error_message) {
        thrown = true;
    }
    CHECK(thrown);
}
TEST_CASE("User: отправка кладет сообщение в исходящие") {
    User u("a");
    u.send_message(new SimpleMessage("a", "b", "c"));
    vector<Message*> out = u.take_outbox();
    REQUIRE_EQ(out.size(), 1);
    CHECK_EQ(out[0]->get_text(), "c");
    CHECK_EQ(u.take_outbox().size(), 0);
    delete out[0];
}
TEST_CASE("User: отправка от чужого имени") {
    User u("a");
    Message* m = new SimpleMessage("d", "b", "c");
    bool thrown = false;
    try {
        u.send_message(m);
    } catch (const char* error_message) {
        thrown = true;
    }
    CHECK(thrown);
    delete m;
}
