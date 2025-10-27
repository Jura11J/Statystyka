#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <random>
#include <algorithm>

using namespace std;

// ---- U(0,1) z <random> (przenośne) ----
double U01(mt19937_64& rng) {
    static uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(rng);
}

// ---- Losowanie z f(x)=6(2x-1)^2 na [1/2,1] metodą inwersji ----
// F(x) = (2x-1)^3  =>  U = F(x)  =>  x = (1 + U^{1/3}) / 2
double sample_fx(mt19937_64& rng) {
    double U = U01(rng);
    return 0.5 * (1.0 + cbrt(U));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int N = 10000;   // liczba próbek
    const int BINS = 10;   // liczba koszyków histogramu
    mt19937_64 rng(12345); // ziarno

    vector<double> x;
    x.reserve(N);
    for (int i = 0; i < N; ++i) x.push_back(sample_fx(rng));

    cout << fixed << setprecision(8);
    cout << "10 probek:\n";
    for (int i = 0; i < min(N,1000); ++i) cout << x[i] << "\n";

    // statystyki
    double mn = 1.0, mx = 0.0, sum = 0.0;
    for (double v : x) { mn = min(mn, v); mx = max(mx, v); sum += v; }
    double mean = sum / N;

    cout << "\nZakres: min=" << mn << "  max=" << mx << "  (teoria: [0.5, 1])\n";
    cout << "Srednia z proby: " << mean << "  (teoria: 0.875)\n";

    // histogram na [0.5,1]
    vector<int> H(BINS, 0);
    for (double v : x) {
        if (v < 0.5) continue;
        int idx = (v >= 1.0) ? (BINS - 1)
                             : int((v - 0.5) / 0.5 * BINS); // 0..BINS-1
        idx = max(0, min(BINS - 1, idx));
        H[idx]++;
    }

    cout << "\nHistogram (" << BINS << " koszykow na [0.5,1]):\n";
    cout << setprecision(3);
    for (int i = 0; i < BINS; ++i) {
        double a = 0.5 + i * (0.5 / BINS);
        double b = 0.5 + (i + 1) * (0.5 / BINS);
        cout << "[" << a << "," << b << "): " << H[i] << "\n";
    }

    return 0;
}
