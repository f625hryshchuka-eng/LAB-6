#ifndef CHECKSUM_H
#define CHECKSUM_H

#include <climits>
#include <cstddef>
#include <ostream>
#include <string>
#include <type_traits>

template <typename T>
class CheckSum {
    static_assert(std::is_trivially_copyable<T>::value,
        "CheckSum: type T must be trivially copyable");

private:
    T value;

    const unsigned char* bytes() const {
        return reinterpret_cast<const unsigned char*>(&value);
    }
    static bool littleEndian();

public:
    explicit CheckSum(const T& v = T());

    void setValue(const T& v);
    const T& getValue() const;

    unsigned int compute() const;
    unsigned int totalBits() const;
    std::string toBinary() const;
    void print(std::ostream& os) const;
};

template <typename T>
CheckSum<T>::CheckSum(const T& v) : value(v) {}

template <typename T>
void CheckSum<T>::setValue(const T& v) { value = v; }

template <typename T>
const T& CheckSum<T>::getValue() const { return value; }

template <typename T>
bool CheckSum<T>::littleEndian() {
    unsigned int probe = 1;
    return *reinterpret_cast<unsigned char*>(&probe) == 1;
}

template <typename T>
unsigned int CheckSum<T>::compute() const {
    const unsigned char* p = bytes();
    unsigned int sum = 0;
    for (std::size_t i = 0; i < sizeof(T); ++i) {
        unsigned char b = p[i];
        while (b) {
            b = static_cast<unsigned char>(b & (b - 1));
            ++sum;
        }
    }
    return sum;
}

template <typename T>
unsigned int CheckSum<T>::totalBits() const {
    return static_cast<unsigned int>(sizeof(T) * CHAR_BIT);
}

template <typename T>
std::string CheckSum<T>::toBinary() const {
    const unsigned char* p = bytes();
    const bool little = littleEndian();
    std::string s;
    for (std::size_t i = 0; i < sizeof(T); ++i) {
        std::size_t idx = little ? sizeof(T) - 1 - i : i;
        for (int bit = CHAR_BIT - 1; bit >= 0; --bit)
            s += ((p[idx] >> bit) & 1) ? '1' : '0';
        if (i + 1 < sizeof(T)) s += ' ';
    }
    return s;
}

template <typename T>
void CheckSum<T>::print(std::ostream& os) const {
    os << "Значення                : " << value << "\n"
        << "Розмір типу             : " << sizeof(T) << " байт (" << totalBits() << " біт)\n"
        << "Машинне зображення      : " << toBinary() << "\n"
        << "Контрольна сума (кільк. одиниць) = " << compute() << "\n";
}

#endif