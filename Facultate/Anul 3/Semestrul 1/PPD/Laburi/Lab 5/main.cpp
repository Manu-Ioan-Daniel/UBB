#include <algorithm>
#include <array>
#include <chrono>
#include <future>
#include <iostream>
#include <random>
#include <string>
#include <thread>
#include <vector>

using Polynomial = std::vector<long long>;

constexpr int nrThreads = 3;
constexpr int karatsubaThreshold = 32;

void calculateCoefficients(const Polynomial& a, const Polynomial& b,
                           Polynomial& result, int start, int step) {
    const int sizeA = static_cast<int>(a.size());
    const int sizeB = static_cast<int>(b.size());

    for (int k = start; k < static_cast<int>(result.size()); k += step) {
        const int first = std::max(0, k - sizeB + 1);
        const int last = std::min(k, sizeA - 1);
        long long sum = 0;
        for (int i = first; i <= last; i++) {
            sum += a[i] * b[k - i];
        }
        result[k] = sum;
    }
}

Polynomial regular(const Polynomial& a, const Polynomial& b) {
    Polynomial result(a.size() + b.size() - 1);
    calculateCoefficients(a, b, result, 0, 1);
    return result;
}

Polynomial regularParallel(const Polynomial& a, const Polynomial& b) {
    Polynomial result(a.size() + b.size() - 1);
    std::vector<std::jthread> threads;
    for (int i = 1; i < nrThreads; i++) {
        threads.emplace_back([&, i] {
            calculateCoefficients(a, b, result, i, nrThreads);
        });
    }
    calculateCoefficients(a, b, result, 0, nrThreads);
    for (auto& thread : threads) {
        thread.join();
    }
    return result;
}

Polynomial karatsubaRecursive(const Polynomial& a, const Polynomial& b, bool parallel) {
    if (a.size() <= karatsubaThreshold) {
        return regular(a, b);
    }

    const auto half = a.size() / 2;
    const Polynomial lowA(a.begin(), a.begin() + half);
    const Polynomial highA(a.begin() + half, a.end());
    const Polynomial lowB(b.begin(), b.begin() + half);
    const Polynomial highB(b.begin() + half, b.end());
    Polynomial sumA(half);
    Polynomial sumB(half);

    for (std::size_t i = 0; i < half; i++) {
        sumA[i] = lowA[i] + highA[i];
        sumB[i] = lowB[i] + highB[i];
    }

    Polynomial low;
    Polynomial high;
    Polynomial middle;
    if (parallel) {
        auto lowTask = std::async(std::launch::async, [&] {
            return karatsubaRecursive(lowA, lowB, false);
        });
        auto highTask = std::async(std::launch::async, [&] {
            return karatsubaRecursive(highA, highB, false);
        });
        middle = karatsubaRecursive(sumA, sumB, false);
        low = lowTask.get();
        high = highTask.get();
    } else {
        low = karatsubaRecursive(lowA, lowB, false);
        high = karatsubaRecursive(highA, highB, false);
        middle = karatsubaRecursive(sumA, sumB, false);
    }

    Polynomial result(2 * a.size() - 1);
    for (std::size_t i = 0; i < middle.size(); i++) {
        result[i] += low[i];
        result[i + half] += middle[i] - low[i] - high[i];
        result[i + 2 * half] += high[i];
    }
    return result;
}

Polynomial karatsuba(const Polynomial& a, const Polynomial& b, bool parallel) {
    std::size_t size = 1;
    while (size < std::max(a.size(), b.size())) {
        size *= 2;
    }

    Polynomial paddedA = a;
    Polynomial paddedB = b;
    paddedA.resize(size);
    paddedB.resize(size);
    auto result = karatsubaRecursive(paddedA, paddedB, parallel);
    result.resize(a.size() + b.size() - 1);
    return result;
}

Polynomial toDigits(const std::string& number) {
    Polynomial digits;
    for (auto it = number.rbegin(); it != number.rend(); ++it) {
        digits.push_back(*it - '0');
    }
    return digits;
}

std::string toNumber(Polynomial digits) {
    long long carry = 0;
    for (auto& digit : digits) {
        const long long value = digit + carry;
        digit = value % 10;
        carry = value / 10;
    }
    while (carry > 0) {
        digits.push_back(carry % 10);
        carry /= 10;
    }
    while (digits.size() > 1 && digits.back() == 0) {
        digits.pop_back();
    }

    std::string number;
    for (auto it = digits.rbegin(); it != digits.rend(); ++it) {
        number += static_cast<char>('0' + *it);
    }
    return number;
}

template <typename Multiply>
bool measure(const char* name, Multiply multiply) {
    std::array<double, 5> times{};
    for (auto& time : times) {
        const auto start = std::chrono::steady_clock::now();
        const bool correct = multiply();
        const auto end = std::chrono::steady_clock::now();
        if (!correct) {
            std::cout << name << " - rezultat gresit\n";
            return false;
        }
        time = std::chrono::duration<double, std::milli>(end - start).count();
    }
    std::sort(times.begin(), times.end());
    std::cout << name << " " << times[times.size() / 2] << " ms\n";
    return true;
}

template <typename Check>
bool compare(const Polynomial& a, const Polynomial& b, Check check) {
    return measure("Regular secvential", [&] { return check(regular(a, b)); }) &&
           measure("Regular paralel", [&] { return check(regularParallel(a, b)); }) &&
           measure("Karatsuba secvential", [&] { return check(karatsuba(a, b, false)); }) &&
           measure("Karatsuba paralel", [&] { return check(karatsuba(a, b, true)); });
}

int main() {
    if (regular({2, -3, 1}, {4, 5}) != Polynomial{8, -2, -11, 5} ||
        toNumber(regular(toDigits("999"), toDigits("99"))) != "98901" ||
        toNumber(regular(toDigits("000"), toDigits("99"))) != "0") {
        std::cout << "Verificarea initiala a esuat\n";
        return 1;
    }

    std::mt19937 generator(42);
    std::uniform_int_distribution<int> coefficients(-9, 9);
    std::uniform_int_distribution<int> digits(0, 9);
    const int sizes[][2] = {{511, 389}, {2048, 2048}, {8192, 8192}};

    std::cout << "Fire folosite in variantele paralele " << nrThreads << "\n";
    for (const auto& size : sizes) {
        Polynomial a(size[0]);
        Polynomial b(size[1]);
        for (auto& coefficient : a) {
            coefficient = coefficients(generator);
        }
        for (auto& coefficient : b) {
            coefficient = coefficients(generator);
        }

        std::cout << "\nPolinoame cu " << a.size() << " si " << b.size() << " coeficienti\n";
        const auto expected = regular(a, b);
        if (!compare(a, b, [&](const Polynomial& result) { return result == expected; })) {
            return 1;
        }
    }

    for (const auto& size : sizes) {
        std::string first(size[0], '1');
        std::string second(size[1], '2');
        for (std::size_t i = 1; i < first.size(); i++) {
            first[i] = static_cast<char>('0' + digits(generator));
        }
        for (std::size_t i = 1; i < second.size(); i++) {
            second[i] = static_cast<char>('0' + digits(generator));
        }

        const auto a = toDigits(first);
        const auto b = toDigits(second);
        std::cout << "\nNumere mari cu " << a.size() << " si " << b.size() << " cifre\n";
        const auto expected = toNumber(regular(a, b));
        if (!compare(a, b, [&](const Polynomial& result) { return toNumber(result) == expected; })) {
            return 1;
        }
    }

    std::cout << "\nToate rezultatele coincid\n";
    return 0;
}
