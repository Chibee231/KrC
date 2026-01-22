#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>

using namespace std;

struct point {
    int i, j;
};

int main() {
    setlocale(LC_ALL, "Russian");

    ifstream input("input.txt");
    ofstream output("output.txt");

    if (!input || !output) {
        cerr << "Ошибка открытия файлов!" << endl;
        return 1;
    }

    int n, m;
    input >> n >> m;

    if (n <= 0 || m <= 0 || n > 16 || m > 16) {
        cout << "Некорректные размеры лабиринта" << endl;
        output << fixed << setprecision(4) << 0.0000 << endl;
        return 0;
    }

    char lab[16][16];
    int d[16][16] = { 0 };
    long long totalPaths[16][16] = { 0 };
    long long safePaths[16][16] = { 0 };

    int si = -1, sj = -1, fi = -1, fj = -1;
    int sCount = 0, fCount = 0;

    // Чтение и проверка лабиринта (БЕЗ вывода)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            input >> lab[i][j];

            // Проверка на недопустимые символы
            if (lab[i][j] != '.' &&
                lab[i][j] != '#' &&
                lab[i][j] != 's' &&
                lab[i][j] != 'f' &&
                lab[i][j] != 'm') {

                cout << "Недопустимый символ в лабиринте" << endl;
                output << fixed << setprecision(4) << 0.0000 << endl;
                return 0;
            }

            if (lab[i][j] == 's') {
                si = i; sj = j;
                sCount++;
            }
            if (lab[i][j] == 'f') {
                fi = i; fj = j;
                fCount++;
            }
        }
    }

    if (sCount != 1 || fCount != 1) {
        cout << "Ошибка: должно быть ровно по одному s и f" << endl;
        output << fixed << setprecision(4) << 0.0000 << endl;
        return 0;
    }

    int di[4] = { -1, 0, 1, 0 };
    int dj[4] = { 0, 1, 0, -1 };

    point queue[256];
    int head = 0, tail = 0;

    d[si][sj] = 1;
    queue[tail++] = { si, sj };

    // BFS
    while (head < tail) {
        point p = queue[head++];

        for (int k = 0; k < 4; k++) {
            int ni = p.i + di[k];
            int nj = p.j + dj[k];

            if (ni >= 0 && ni < n && nj >= 0 && nj < m) {
                if (lab[ni][nj] != '#' && d[ni][nj] == 0) {
                    d[ni][nj] = d[p.i][p.j] + 1;
                    queue[tail++] = { ni, nj };
                }
            }
        }
    }

    if (d[fi][fj] == 0) {
        cout << "Путь не найден!" << endl;
        output << fixed << setprecision(4) << 0.0000 << endl;
        return 0;
    }

    int shortestDist = d[fi][fj] - 1;

    totalPaths[si][sj] = 1;
    safePaths[si][sj] = 1;

    for (int dist = 0; dist <= shortestDist; dist++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (d[i][j] == dist + 1) {
                    bool isMine = (lab[i][j] == 'm');

                    for (int k = 0; k < 4; k++) {
                        int ni = i + di[k];
                        int nj = j + dj[k];

                        if (ni >= 0 && ni < n && nj >= 0 && nj < m) {
                            if (d[ni][nj] == dist + 2) {
                                totalPaths[ni][nj] += totalPaths[i][j];
                                if (!isMine) {
                                    safePaths[ni][nj] += safePaths[i][j];
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    double probability = 0.0;
    if (totalPaths[fi][fj] > 0) {
        probability = (double)safePaths[fi][fj] / totalPaths[fi][fj];
    }

    output << fixed << setprecision(4) << probability << endl;
    return 0;
}
