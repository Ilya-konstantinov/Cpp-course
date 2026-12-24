#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
int n;
std::vector<std::string> name;
std::vector<std::vector<float>> d;
float dist(float lat1, float lon1, float lat2, float lon2) {
    float k = 3.1416 / 180;
    float a = std::sin((lat2 - lat1) * k / 2) * std::sin((lat2 - lat1) * k / 2) + std::cos(lat1 * k) * std::cos(lat2 * k) * std::sin((lon2 - lon1) * k / 2) * std::sin((lon2 - lon1) * k / 2);
    return 2 * 6371 * std::asin(std::sqrt(a));
}
float routeLen(std::vector<int> &route) {
    float sum = 0;
    for (int i = 0; i + 1 < n; i++) {
        sum += d[route[i]][route[i + 1]];
    }
    return sum;
}
std::vector<int> greedy(int last) {
    std::vector<bool> used(n, false);
    std::vector<int> route = {0};
    used[0] = true;
    if (last != -1) {
        used[last] = true;
    }
    while ((int)route.size() < n) {
        int cur = route.back();
        int nxt = last;
        for (int j = 0; j < n; j++) {
            if (!used[j] && (nxt == last || d[cur][j] < d[cur][nxt])) {
                nxt = j;
            }
        }
        route.push_back(nxt);
        used[nxt] = true;
    }
    return route;
}
void twoOpt(std::vector<int> &route, int from, int to) {
    bool improved = true;
    while (improved) {
        improved = false;
        for (int i = from; i < to; i++) {
            for (int j = i + 1; j <= to; j++) {
                float before = 0;
                float after = 0;
                if (i > 0) {
                    before += d[route[i - 1]][route[i]];
                    after += d[route[i - 1]][route[j]];
                }
                if (j < n - 1) {
                    before += d[route[j]][route[j + 1]];
                    after += d[route[i]][route[j + 1]];
                }
                if (after < before - 0.001) {
                    std::reverse(route.begin() + i, route.begin() + j + 1);
                    improved = true;
                }
            }
        }
    }
}
std::vector<int> exact(int start, int last) {
    int full = (1 << n) - 1;
    std::vector<float> dp((full + 1) * n, 1e9);
    for (int i = 0; i < n; i++) {
        if (start == -1 || i == start) {
            dp[(1 << i) * n + i] = 0;
        }
    }
    for (int mask = 1; mask <= full; mask++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int nm = mask | (1 << j);
                if (nm != mask && dp[mask * n + i] + d[i][j] < dp[nm * n + j]) {
                    dp[nm * n + j] = dp[mask * n + i] + d[i][j];
                }
            }
        }
    }
    int cur = last;
    if (last == -1) {
        cur = 0;
        for (int i = 0; i < n; i++) {
            if (dp[full * n + i] < dp[full * n + cur]) {
                cur = i;
            }
        }
    }
    std::vector<int> route;
    int mask = full;
    while (mask != 0) {
        route.push_back(cur);
        int prev = mask ^ (1 << cur);
        for (int i = 0; i < n; i++) {
            if ((prev & (1 << i)) && dp[prev * n + i] + d[i][cur] == dp[mask * n + cur]) {
                cur = i;
                break;
            }
        }
        mask = prev;
    }
    std::reverse(route.begin(), route.end());
    return route;
}
void print(std::string title, std::vector<int> &route, float base) {
    float len = routeLen(route);
    std::cout << title << ": " << std::round(len) << " km, экономия " << std::round((base - len) / base * 1000) / 10 << "%" << std::endl;
    for (int i = 0; i < n; i++) {
        std::cout << name[route[i]] << " ";
    }
    std::cout << std::endl << std::endl;
}
int main() {
    std::ifstream fin("tracks.txt");
    fin >> n;
    name.resize(n);
    std::vector<float> lat(n);
    std::vector<float> lon(n);
    for (int i = 0; i < n; i++) {
        fin >> name[i] >> lat[i] >> lon[i];
    }
    d.assign(n, std::vector<float>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            d[i][j] = dist(lat[i], lon[i], lat[j], lon[j]);
        }
    }
    std::vector<int> real(n);
    for (int i = 0; i < n; i++) {
        real[i] = i;
    }
    float base = routeLen(real);
    std::vector<int> gr = greedy(-1);
    std::vector<int> opt = gr;
    twoOpt(opt, 0, n - 1);
    std::vector<int> grFix = greedy(n - 1);
    std::vector<int> optFix = grFix;
    twoOpt(optFix, 1, n - 2);
    std::vector<int> best = exact(-1, -1);
    std::vector<int> bestFix = exact(0, n - 1);
    print("Настоящий календарь 2026", real, base);
    print("Ближайший сосед", gr, base);
    print("2-opt", opt, base);
    print("Метод Хелда-Карпа", best, base);
    print("Ближайший сосед, фиксированные начало и конец", grFix, base);
    print("2-opt, фиксированные начало и конец", optFix, base);
    print("Метод Хелда-Карпа, фиксированные начало и конец", bestFix, base);
}
