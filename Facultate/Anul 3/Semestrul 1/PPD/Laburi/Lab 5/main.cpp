#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <future>
#include <iostream>
#include <thread>
#include <vector>

using namespace std;
using Polynomial = vector<long long>;

constexpr int NR_THREADS = 4;
constexpr int KARATSUBA_THRESHOLD = 32;

Polynomial regularSequential(const Polynomial& a, const Polynomial& b) {
    Polynomial res(a.size() + b.size() - 1, 0);
    for (size_t i = 0; i < a.size(); i++) {
        for (size_t j = 0; j < b.size(); j++) {
            res[i + j] += a[i] * b[j];
        }
    }
    return res;
}

void workerRegular(const Polynomial& a, const Polynomial& b, Polynomial& res, const int start, const int step) {
    const int n = a.size();
    const int m = b.size();
    for (int k = start; k < static_cast<int>(res.size()); k += step) {
        long long sum = 0;
        const int first = max(0, k - m + 1);
        const int last = min(k, n - 1);
        for (int i = first; i <= last; i++) {
            sum += a[i] * b[k - i];
        }
        res[k] = sum;
    }
}

Polynomial regularParallel(const Polynomial& a, const Polynomial& b) {
    Polynomial res(a.size() + b.size() - 1, 0);
    vector<thread> threads;

    threads.reserve(NR_THREADS);
    for (int t = 0; t < NR_THREADS; t++) {
        threads.emplace_back(workerRegular, cref(a), cref(b), ref(res), t, NR_THREADS);
    }
    for (auto& t : threads) {
        t.join();
    }
    return res;
}

Polynomial karatsubaRec(const Polynomial& a, const Polynomial& b, int parallel) {
    const int n = a.size();
    if (n <= KARATSUBA_THRESHOLD) {
        return regularSequential(a, b);
    }

    const int half = n / 2;
    Polynomial lowA(a.begin(), a.begin() + half);
    Polynomial highA(a.begin() + half, a.end());
    Polynomial lowB(b.begin(), b.begin() + half);
    Polynomial highB(b.begin() + half, b.end());

    Polynomial sumA(half), sumB(half);
    for (int i = 0; i < half; i++) {
        sumA[i] = lowA[i] + highA[i];
        sumB[i] = lowB[i] + highB[i];
    }

    Polynomial low, high, middle;
    if (parallel<3) {
        auto f1 = async(launch::async, karatsubaRec, lowA, lowB, parallel+1);
        auto f2 = async(launch::async, karatsubaRec, highA, highB, parallel+1);
        middle = karatsubaRec(sumA, sumB, parallel+1);
        low = f1.get();
        high = f2.get();
    } else {
        low = karatsubaRec(lowA, lowB, parallel);
        high = karatsubaRec(highA, highB, parallel);
        middle = karatsubaRec(sumA, sumB, parallel);
    }

    Polynomial res(2 * n - 1, 0);
    for (size_t i = 0; i < middle.size(); i++) {
        res[i] += low[i];
        res[i + half] += middle[i] - low[i] - high[i];
        res[i + 2 * half] += high[i];
    }
    return res;
}

Polynomial karatsuba(const Polynomial& a, const Polynomial& b, int parallel) {
    size_t size = 1;
    while (size < max(a.size(), b.size())) {
        size *= 2;
    }

    Polynomial padA = a, padB = b;
    padA.resize(size, 0);
    padB.resize(size, 0);

    Polynomial res = karatsubaRec(padA, padB, parallel);
    res.resize(a.size() + b.size() - 1);
    return res;
}

void runBenchmark(int sizeA, int sizeB) {
    Polynomial a(sizeA), b(sizeB);
    for (int i = 0; i < sizeA; i++) a[i] = rand() % 19 - 9;
    for (int i = 0; i < sizeB; i++) b[i] = rand() % 19 - 9;

    cout << "\n=== Polinoame (" << sizeA << " x " << sizeB << ") ===\n";

    auto t1 = chrono::steady_clock::now();
    Polynomial r1 = regularSequential(a, b);
    auto t2 = chrono::steady_clock::now();
    cout << "Regular secvential:   " << chrono::duration<double, milli>(t2 - t1).count() << " ms\n";

    t1 = chrono::steady_clock::now();
    Polynomial r2 = regularParallel(a, b);
    t2 = chrono::steady_clock::now();
    cout << "Regular paralel:      " << chrono::duration<double, milli>(t2 - t1).count() << " ms\n";

    t1 = chrono::steady_clock::now();
    Polynomial r3 = karatsuba(a, b, 3);
    t2 = chrono::steady_clock::now();
    cout << "Karatsuba secvential: " << chrono::duration<double, milli>(t2 - t1).count() << " ms\n";

    t1 = chrono::steady_clock::now();
    Polynomial r4 = karatsuba(a, b, 0);
    t2 = chrono::steady_clock::now();
    cout << "Karatsuba paralel:    " << chrono::duration<double, milli>(t2 - t1).count() << " ms\n";

    if (r1 != r2 || r1 != r3 || r1 != r4) {
        cout << "wtf\n";
    }
}

int main() {
    srand(time(nullptr));

    if (regularSequential({2, -3, 1}, {4, 5}) != Polynomial{8, -2, -11, 5}) {
        cout << "cooked\n";
        return 1;
    }

    int sizes[] = {1, 500, 2048, 8192};
    for (const int s : sizes) {
        runBenchmark(s, s);
    }

    return 0;
}