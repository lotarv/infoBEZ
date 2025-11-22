#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> LS(n);  // уровни субъектов
    vector<int> LO(m);  // уровни объектов

    // Читаем уровни субъектов
    for (int i = 0; i < n; i++) {
        cin >> LS[i];
    }

    // Читаем уровни объектов
    for (int j = 0; j < m; j++) {
        cin >> LO[j];
    }

    bool ok = true;

    // Проверяем матрицу прав
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {

            string rights;
            cin >> rights;     // одно из: r, w, rw, -, 0

            bool canRead  = (rights == "r"  || rights == "rw");
            bool canWrite = (rights == "w"  || rights == "rw");

            // Правило 1: субъект не может читать объект более высокого уровня
            if (canRead) {
                if (LS[i] < LO[j]) {
                    ok = false;
                }
            }

            // Правило 2: субъект не может писать в объект более низкого уровня
            if (canWrite) {
                if (LS[i] > LO[j]) {
                    ok = false;
                }
            }
        }
    }

    if (ok) cout << "YES\n";
    else    cout << "NO\n";

    return 0;
}
