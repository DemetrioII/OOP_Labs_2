#include <iostream>
#include <algorithm>

class MyException : public std::exception {
private:
    std::string message;

public:
    MyException(const std::string& msg) : message(msg) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

class NegativeNumber : public MyException {
public:
    NegativeNumber() : MyException("В ответе отрицательное число. Класс не предусматривает работу с отрицательными числами") {}
};

class Octal 
{
public:
    Octal() : aSize(0), a(nullptr) {}
    Octal(const size_t & n, unsigned char t = 0);
    Octal(const std::initializer_list<unsigned char> &t);
    Octal(const std::string &t);

    Octal(const Octal& other);
    Octal(Octal&& other) noexcept;

    Octal add(const Octal& other);
    Octal sub(const Octal& other);

    bool equals(const Octal& other) const;

    std::ostream& print(std::ostream& outputStream);

    virtual ~Octal() noexcept;
private:
    size_t aSize;
    unsigned char* a;
};
