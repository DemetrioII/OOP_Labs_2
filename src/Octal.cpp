#include "../include/Octal.h"
#include <exception>

Octal::Octal(const size_t & n, unsigned char t) {
    aSize = n;
    a = new unsigned char[aSize];

    for (size_t i = 0; i < aSize; ++i) {
        a[i] = t;
    }
}

Octal::Octal(const std::initializer_list<unsigned char>& t) {
    aSize = t.size();
    a = new unsigned char[aSize];

    size_t index = 0;
    for (const auto& value : t) {
        a[index++] = value;
    }
}

Octal::Octal(const std::string& t) {
    aSize = t.size();
    a = new unsigned char[aSize];

    size_t index = 0;
    for (const auto& value : t) {
        a[index++] = value;
    }
}

Octal::Octal(Octal&& other) noexcept {
    aSize = other.aSize;
    a = other.a;

    other.aSize = 0;
    other.a = nullptr;
}

Octal::Octal(const Octal& other) {
    aSize = other.aSize;
    a = other.a;
}

Octal Octal::add(const Octal& other) {
    int c = 0;
	Octal result(std::max(this->aSize, other.aSize));
    for (size_t i = 0; i < result.aSize; ++i) {
        result.a[i] = '0' + (c + (this->a[i] - '0') + (other.a[i] - '0'));
        if (result.a[i] >= '8') {
            result.a[i] -= 8;
            c = 1;
        } else {
            c = 0;
        }
    }

    if (c) {
        Octal trueResult(result.aSize + 1);
        size_t index;
        for (index = 0; index < result.aSize; ++index) {
            trueResult.a[index] = result.a[index];
        }
        trueResult.a[index] = '1';
        return trueResult;
    }
    return result;
}

Octal Octal::sub(const Octal& other) {
    Octal result(aSize);
    try {
        if (other.aSize > aSize)
            throw NegativeNumber();

        int c = 0;
        size_t index;
        for (index = 0; index < other.aSize; ++index) {
            if (a[index] - c >= other.a[index]) {
                result.a[index] = '0' + a[index] - c - other.a[index];
                c = 0;
            } else {
                result.a[index] = '0' + a[index] - c + 8 - other.a[index];
                c = 1;
            }
        }
        for (; index < aSize; ++index)
            result.a[index] = a[index];
        if (c) {
            if (index < aSize && a[index] > '0') {
                --a[index];
            } else {
                throw NegativeNumber();
            }
        }
    } catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
        return Octal();
    }
    return result;
}

bool Octal::equals(const Octal& other) const {
    if (aSize != other.aSize) return false;

    for (size_t index = 0; index < aSize; ++index) {
        if (a[index] != other.a[index]) 
            return false;
    }
    return true;
}

std::ostream& Octal::print(std::ostream& outputStream) {
    if (aSize == 0)
        return outputStream;
    
    for (size_t i = aSize - 1; i > 0; --i) {
        outputStream << a[i];
    }
    outputStream << a[0] << std::endl;
    return outputStream;
}

Octal::~Octal() noexcept {
    if (a != nullptr) {
        delete[] a;
        a = nullptr;
    }

    aSize = 0;
}
