#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "task3.h"
TEST_CASE("MessageService: очередь и стоимость") {
    MessageService s;
    Message* e = new Email("a", "b", "cd", "asd");
    Message* l = new Letter("a", "b", "cd", "12345");
    s.enqueue(e);
    s.enqueue(l);
    CHECK_EQ(s.pending_count(), 2);
    CHECK_EQ(s.total_cost(), e->cost() + l->cost());
}
TEST_CASE("MessageService: enqueue nullptr") {
    MessageService s;
    bool thrown = false;
    try {
        s.enqueue(nullptr);
    } catch (const char* error_message) {
        thrown = true;
    }
    CHECK(thrown);
    CHECK_EQ(s.pending_count(), 0);
}
TEST_CASE("MessageService: доставка по порядку") {
    MessageService s;
    User a("a");
    User b("b");
    s.add_user(&a);
    s.add_user(&b);
    s.enqueue(new Email("a", "b", "first", "s1"));
    s.enqueue(new Email("a", "b", "second", "s2"));
    s.deliver_next();
    REQUIRE_EQ(b.inbox_size(), 1);
    CHECK_EQ(b.get_inbox()[0]->get_text(), "first");
    CHECK_EQ(s.pending_count(), 1);
}
TEST_CASE("MessageService: пустая очередь") {
    MessageService s;
    bool thrown = false;
    try {
        s.deliver_next();
    } catch (const char* error_message) {
        thrown = true;
    }
    CHECK(thrown);
}
TEST_CASE("MessageService: неизвестный получатель") {
    MessageService s;
    User a("a");
    s.add_user(&a);
    s.enqueue(new Email("a", "no", "cd", "s"));
    bool thrown = false;
    try {
        s.deliver_next();
    } catch (const char* error_message) {
        thrown = true;
    }
    CHECK(thrown);
    CHECK_EQ(s.pending_count(), 1);
}
TEST_CASE("User и MessageService: отправка через пользователя") {
    MessageService s;
    User a("a");
    User b("b");
    s.add_user(&a);
    s.add_user(&b);
    a.send_message(new Letter("a", "b", "cd", "654321"));
    s.collect_messages();
    s.deliver_next();
    CHECK_EQ(b.inbox_size(), 1);
    CHECK_EQ(s.pending_count(), 0);
}
