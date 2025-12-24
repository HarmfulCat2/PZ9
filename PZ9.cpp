#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <cmath>
#include <limits>

template <typename T>
class ArrayT {
private:
    T* data;
    int size;

public:
    ArrayT() : data(nullptr), size(0) {}

    explicit ArrayT(int n) : data(nullptr), size(0) {
        if (n < 0) throw std::invalid_argument("Size can't be negative");
        size = n;
        data = (size > 0) ? new T[size] : nullptr;
        for (int i = 0; i < size; i++) data[i] = T{};
    }

    ArrayT(const ArrayT& other) : data(nullptr), size(other.size) {
        data = (size > 0) ? new T[size] : nullptr;
        for (int i = 0; i < size; i++) data[i] = other.data[i];
    }

    ArrayT& operator=(const ArrayT& other) {
        if (this == &other) return *this;
        delete[] data;
        size = other.size;
        data = (size > 0) ? new T[size] : nullptr;
        for (int i = 0; i < size; i++) data[i] = other.data[i];
        return *this;
    }

    ~ArrayT() {
        delete[] data;
    }

    int getSize() const { return size; }

    T& operator[](int index) {
        if (index < 0 || index >= size) throw std::out_of_range("Index out of range");
        return data[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= size) throw std::out_of_range("Index out of range");
        return data[index];
    }

    void set(int index, const T& value) {
        if (index < 0 || index >= size) throw std::out_of_range("Index out of range");
        data[index] = value;
    }

    template <typename U = T, typename std::enable_if_t<std::is_arithmetic_v<U>, int> = 0>
    void setNumeric(int index, U value) {
        if (index < 0 || index >= size) throw std::out_of_range("Index out of range");

        if constexpr (std::is_floating_point_v<U>) {
            if (!std::isfinite(static_cast<double>(value))) {
                throw std::invalid_argument("Value must be finite (not NaN/Inf)");
            }
        }

        data[index] = static_cast<T>(value);
    }

    double distanceTo(const ArrayT& other) const {
        if (size != other.size) throw std::invalid_argument("Arrays must have the same size");

        if constexpr (!std::is_arithmetic_v<T>) {
            throw std::bad_typeid();
        }
        else {
            long double sum = 0.0L;
            for (int i = 0; i < size; i++) {
                long double diff = static_cast<long double>(data[i]) - static_cast<long double>(other.data[i]);
                sum += diff * diff;
            }
            return std::sqrt(static_cast<double>(sum));
        }
    }

    friend std::ostream& operator<<(std::ostream& os, const ArrayT& a) {
        os << "[ ";
        for (int i = 0; i < a.size; i++) os << a.data[i] << " ";
        os << "]";
        return os;
    }
};

int main() {
    setlocale(LC_ALL, "ru");

    ArrayT<int> a(5);
    ArrayT<int> b(5);

    for (int i = 0; i < a.getSize(); i++) a.setNumeric(i, i + 1);
    for (int i = 0; i < b.getSize(); i++) b.setNumeric(i, (i + 1) * 2);

    std::cout << "a = " << a << "\n";
    std::cout << "b = " << b << "\n";
    std::cout << "distance(a, b) = " << a.distanceTo(b) << "\n\n";

    ArrayT<double> c(3);
    c.setNumeric(0, 1.5);
    c.setNumeric(1, 2.5);
    c.setNumeric(2, 3.5);
    std::cout << "c = " << c << "\n\n";

    try {
        ArrayT<std::string> s1(2), s2(2);
        s1.set(0, "hi");
        s1.set(1, "ok");
        s2.set(0, "yo");
        s2.set(1, "no");
        std::cout << "distance(s1, s2) = " << s1.distanceTo(s2) << "\n";
    }
    catch (const std::bad_typeid&) {
        std::cout << "Ошибка: distanceTo доступен только для числовых типов (std::bad_typeid)\n";
    }

    try {
        ArrayT<int> x(2), y(3);
        std::cout << x.distanceTo(y) << "\n";
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }

    return 0;
}