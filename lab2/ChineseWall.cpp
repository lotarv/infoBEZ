#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct SubjOp {
    string op; // "read" или "write"
    int obj;   // номер объекта (0..m-1)
    int firm;  // номер фирмы (0..f-1)
};

struct ObjOp {
    string op; // "read" или "write"
    int subj;  // номер субъекта (0..n-1)
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, f, c;
    if (!(cin >> n >> m >> f >> c)) {
        return 0;
    }

    // objectFirm[j] = номер фирмы-владельца объекта j (0..f-1)
    vector<int> objectFirm(m, -1);

    // firmObjects[i] = список объектов, принадлежащих фирме i
    vector<vector<int>> firmObjects(f);

    // Чтение портфелей фирм
    for (int fi = 0; fi < f; ++fi) {
        int k;
        cin >> k; // сколько объектов у этой фирмы
        for (int t = 0; t < k; ++t) {
            int objNum;
            cin >> objNum; // объекты нумеруются с 1 во входе
            int j = objNum - 1;
            objectFirm[j] = fi;
            firmObjects[fi].push_back(j);
        }
    }

    // firmClasses[fi] = список классов конфликта, в которые входит фирма fi
    vector<vector<int>> firmClasses(f);
    // classes[j] = список фирм, входящих в класс j
    vector<vector<int>> classes(c);

    // Чтение классов конфликта интересов
    for (int ci = 0; ci < c; ++ci) {
        int t;
        cin >> t; // сколько фирм в этом классе
        for (int k = 0; k < t; ++k) {
            int firmNum;
            cin >> firmNum; // фирмы нумеруются с 1
            int fi = firmNum - 1;
            classes[ci].push_back(fi);
            firmClasses[fi].push_back(ci);
        }
    }

    // История операций по субъектам и объектам
    vector<vector<SubjOp>> subjOps(n); // subjOps[i] — операции субъекта i
    vector<vector<ObjOp>>  objOps(m);  // objOps[j]  — операции над объектом j

    // Для каждого субъекта: какая фирма закреплена за ним в каждом классе CI
    // -1 означает, что субъект ещё не работал с этим классом
    vector<vector<int>> chosenFirmInClass(n, vector<int>(c, -1));

    auto reset_history = [&]() {
        for (int i = 0; i < n; ++i) {
            subjOps[i].clear();
            for (int ci = 0; ci < c; ++ci) {
                chosenFirmInClass[i][ci] = -1;
            }
        }
        for (int j = 0; j < m; ++j) {
            objOps[j].clear();
        }
    };

    // Обработка команд
    string cmd;
    while (cin >> cmd) {
        if (cmd == "start") {
            reset_history();
            // По условию ничего выводить не нужно
        } else if (cmd == "read") {
            string sTok, oTok;
            cin >> sTok >> oTok; // например: "s1" "o3"

            int si = stoi(sTok.substr(1)) - 1; // "s1" -> 0
            int oj = stoi(oTok.substr(1)) - 1; // "o3" -> 2

            int firm = objectFirm[oj]; // владелец объекта
            bool allowed = true;

            // Все классы, в которые входит эта фирма
            const auto &clsList = firmClasses[firm];

            for (int ci : clsList) {
                int chosen = chosenFirmInClass[si][ci];
                if (chosen == -1) {
                    // в этом классе субъект ещё не работал — ок
                    continue;
                }
                if (chosen != firm) {
                    // уже закреплена другая фирма в этом классе — конфликт
                    allowed = false;
                    break;
                }
            }

            if (allowed) {
                // Успешное чтение
                cout << "accepted\n";

                // Запоминаем операцию
                subjOps[si].push_back({"read", oj, firm});
                objOps[oj].push_back({"read", si});

                // Закрепляем фирму за субъектом во всех соответствующих классах
                for (int ci : firmClasses[firm]) {
                    if (chosenFirmInClass[si][ci] == -1) {
                        chosenFirmInClass[si][ci] = firm;
                    }
                }
            } else {
                cout << "refused\n";
            }

        } else if (cmd == "write") {
            string sTok, oTok;
            cin >> sTok >> oTok;

            int si = stoi(sTok.substr(1)) - 1;
            int oj = stoi(oTok.substr(1)) - 1;

            int firm = objectFirm[oj];
            bool allowed = true;

            // Проверяем так же, как чтение
            const auto &clsList = firmClasses[firm];
            for (int ci : clsList) {
                int chosen = chosenFirmInClass[si][ci];
                if (chosen == -1) {
                    continue;
                }
                if (chosen != firm) {
                    allowed = false;
                    break;
                }
            }

            if (allowed) {
                cout << "accepted\n";

                // Запоминаем операцию
                subjOps[si].push_back({"write", oj, firm});
                objOps[oj].push_back({"write", si});

                // Закрепляем фирму в классах, если нужно
                for (int ci : firmClasses[firm]) {
                    if (chosenFirmInClass[si][ci] == -1) {
                        chosenFirmInClass[si][ci] = firm;
                    }
                }
            } else {
                cout << "refused\n";
            }

        } else if (cmd == "report") {
            string tok;
            cin >> tok; // либо "s1", либо "o3"

            if (tok[0] == 's') {
                int si = stoi(tok.substr(1)) - 1;
                cout << "Report for subject s" << (si + 1) << ":\n";
                for (const auto &op : subjOps[si]) {
                    cout << "  " << op.op
                         << " o" << (op.obj + 1)
                         << " (F" << (op.firm + 1) << ")\n";
                }
            } else if (tok[0] == 'o') {
                int oj = stoi(tok.substr(1)) - 1;
                cout << "Report for object o" << (oj + 1) << ":\n";
                for (const auto &op : objOps[oj]) {
                    cout << "  " << op.op
                         << " by s" << (op.subj + 1) << "\n";
                }
            }

        } else if (cmd == "brief_case") {
            string ftok;
            cin >> ftok; // "F1" и т.п.
            int fi = stoi(ftok.substr(1)) - 1;
            cout << "Brief case F" << (fi + 1) << ":\n";
            for (int obj : firmObjects[fi]) {
                cout << "  o" << (obj + 1) << "\n";
            }
        }
    }

    return 0;
}
