//
// Created by Admin on 23.09.2025.
//
#include <mystring.hpp>

#include <iostream>
#include <sstream>
#include <string>

int main() {
    // --- Конструктори ---
    my_str_t s0;                              // default
    my_str_t s1(5, 'x');                      // size + char
    my_str_t s2("hello");                     // from const char*
    std::string hw = "world";
    my_str_t s3(hw);                          // from std::string
    my_str_t s4 = s2;                         // copy ctor
    my_str_t s5 = my_str_t("move-me");        // move ctor

    // --- Присвоєння ---
    s0 = s1;                                  // copy assignment
    s1 = my_str_t("tmp");                     // move assignment

    // --- Запитальні ---
    std::cout << "s0.size=" << s0.size()
              << " cap=" << s0.capacity()
              << " empty=" << (s0.empty() ? "yes" : "no") << "\n";
    std::cout << "s2.c_str() = " << s2.c_str() << "\n";

    // --- Доступ ---
    if (s0.size() > 0) {
        char first = s0.at(0);
        std::cout << "s0.at(0) = " << first << "\n";
        s0[0] = 'Y';                          // operator[]
    }

    // --- reserve / resize / shrink_to_fit ---
    s0.reserve(s0.size() + 20);
    s0.resize(10, '_');
    s0.shrink_to_fit();

    // --- append (усі твої варіанти) ---
    s0.append("Z");
    s0.append(my_str_t("QQ"));
    // якщо маєш append(char) — розкоментуй:
    // s0.append('!');

    // --- insert (пристосуй індекси/сигнатури під свої) ---
    // Припустимо, є insert(pos, const my_str_t&) і insert(pos, const char*)
    s0.insert(1, my_str_t("INS"));
    s0.insert(0, "BEGIN");

    // --- erase(begin, count) ---
    s0.erase(2, 3);

    std::cout << "s0 = " << s0 << "\n";       // operator<<

    // --- find(...) + not_found ---
    size_t p1 = s0.find("IN");
    size_t p2 = s0.find(my_str_t("_"));
    if (p1 != my_str_t::not_found) std::cout << "found \"IN\" at " << p1 << "\n";
    if (p2 == my_str_t::not_found) std::cout << "\"_\" not found\n";

    // --- swap ---
    s0.swap(s2);
    std::cout << "after swap, s0=" << s0 << " s2=" << s2 << "\n";

    // --- clear ---
    s2.clear();
    std::cout << "s2 cleared, size=" << s2.size() << " empty=" << (s2.empty() ? "yes" : "no") << "\n";

    // --- operator>> без ручного вводу (через istringstream) ---
    std::istringstream iss("token123   next");
    my_str_t in1, in2;
    iss >> in1;  // читає перше слово до whitespace
    iss >> in2;  // друге слово
    std::cout << "in1=" << in1 << " in2=" << in2 << "\n";

    return 0;
}
