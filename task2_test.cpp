#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "task2.h"
TEST_CASE("Email: тип и стоимость") {
    Email e("a", "b", string(100, 'a'), "c");
    CHECK_EQ(e.type(), "email");
    CHECK_EQ(e.cost(), 2.0);
}
TEST_CASE("Email: preview длинного и короткого текста") {
    Email longer("abc", "b", "abcdefghijklmnopqrstuvwxyz", "cd");
    Email shorter("abc", "b", "short", "cd");
    CHECK_EQ(longer.preview(), "cd abcdefghijklmnopqrst.!");
    CHECK_EQ(shorter.preview(), "asd short?");
}
TEST_CASE("Email: пустая тема") {
    bool thrown = false;
    try {
        Email e("abc", "bcd", "ds", "");
    } catch (const char* error_message) {
        thrown = true;
    }
    CHECK(thrown);
}
TEST_CASE("Letter: тип и стоимость") {
    Letter l("abc", "bcd", string(100, 'a'), "123");
    CHECK_EQ(l.type(), "letter");
    CHECK_EQ(l.cost(), 15.0);
}
TEST_CASE("Letter: неправильный индекс") {
    bool short_thrown = false;
    bool letters_thrown = false;
    try {
        Letter l("abc", "bcd", "asd", "1201");
    } catch (const char* error_message) {
        short_thrown = true;
    }
    try {
        Letter l("abc", "bcd", "cd", "12a456");
    } catch (const char* error_message) {
        letters_thrown = true;
    }
    CHECK(short_thrown);
    CHECK(letters_thrown);
}
