#include <iostream>
#include <random>
#include <ctime>
#include <iomanip>

using namespace std;

int main()
{
    system("chcp 1251");
    srand(time(0));
    int N, size = 0;

    cout << "Введите количество вершин: ";
    cin >> N;

    // Создание матрицы смежности для ориентированного графа
    int** G = new int* [N];
    for (int i = 0; i < N; i++) {
        G[i] = new int[N];
    }

    int* loop = new int[N]();
    int* deg = new int[N]();  

    // Генерация матрицы смежности для ориентированного графа
    cout << "\n--- ОРИЕНТИРОВАННЫЙ ГРАФ ---" << endl;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            G[i][j] = rand() % 2;
            size += G[i][j];
        }
    }

    // Вывод матрицы смежности
    cout << "Матрица смежности (ориентированный граф):" << endl;
    cout << "   ";
    for (int j = 0; j < N; j++) {
        cout << setw(3) << j;
    }
    cout << "\n   ";
    for (int j = 0; j < N; j++) {
        cout << "---";
    }
    cout << endl;

    for (int i = 0; i < N; i++) {
        cout << i << " |";
        for (int j = 0; j < N; j++) {
            cout << setw(3) << G[i][j];
        }
        cout << endl;
    }

    // Расчет петель и полных степеней вершин
    for (int i = 0; i < N; i++) {
        loop[i] = G[i][i];  
        for (int j = 0; j < N; j++) {
        
            if (i != j) {
                deg[i] += G[i][j];  
                deg[i] += G[j][i];  
            }
        }
        
        deg[i] += loop[i] * 2;
    }

    // Вывод степеней вершин
    cout << "\nСтепени вершин:" << endl;
    for (int i = 0; i < N; i++) {
        cout << "Вершина " << i << ": петля=" << loop[i]
            << ", полная степень=" << deg[i] << endl;
    }

    // Анализ особых вершин 
    cout << "\n--- АНАЛИЗ ОСОБЫХ ВЕРШИН ---" << endl;
    bool found_any = false;

    for (int i = 0; i < N; i++) {
        
        if ((loop[i] == 0 && deg[i] == 0) || (loop[i] == 1 && deg[i] == 2)) {
            cout << "изолированная: " << i << endl;
            found_any = true;
        }

        if (deg[i] == 1) {
            cout << "концевая: " << i << endl;
            found_any = true;
        }

        if ((deg[i] - 2 * loop[i]) == 2 * (N - 1)) {
            cout << "доминирующая: " << i << endl;
            found_any = true;
        }
    }

    if (!found_any) {
        cout << "Особых вершин не найдено" << endl;
    }

    cout << "размер графа (количество дуг): " << size << endl;

    // ПОСТРОЕНИЕ МАТРИЦЫ ИНЦИДЕНТНОСТИ ДЛЯ ОРИЕНТИРОВАННОГО ГРАФА
    cout << "\n--- МАТРИЦА ИНЦИДЕНТНОСТИ ---" << endl;

    // Подсчет количества дуг
    int M = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (G[i][j] == 1) {
                M++;
            }
        }
    }

    cout << "Количество вершин: " << N << endl;
    cout << "Количество дуг: " << M << endl;

    // Создание матрицы инцидентности
    int** inc = new int* [N];
    for (int i = 0; i < N; i++) {
        inc[i] = new int[M](); 
    }

    // Заполнение матрицы инцидентности для ориентированного графа
    int arc_index = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (G[i][j] == 1) {
                if (i == j) {
                   
                    inc[i][arc_index] = 2;
                }
                else {
                    
                    inc[i][arc_index] = -1; 


                    inc[j][arc_index] = 1;  
                }
                arc_index++;
            }
        }
    }

    // Вывод матрицы инцидентности
    cout << "\nМатрица инцидентности (" << N << " × " << M << "):" << endl;

    // Заголовок с номерами дуг
    cout << left << setw(6) << "В\\Д";
    for (int j = 0; j < M; j++) {
        cout << setw(4) << j;
    }
    cout << endl;

    cout << setw(6) << "---";
    for (int j = 0; j < M; j++) {
        cout << setw(4) << "---";
    }
    cout << endl;

    // Сама матрица
    for (int i = 0; i < N; i++) {
        cout << "v" << left << setw(4) << i << "|";
        for (int j = 0; j < M; j++) {
            cout << setw(4) << inc[i][j];
        }
        cout << endl;
    }

    // АНАЛИЗ ОСОБЫХ ВЕРШИН ПО МАТРИЦЕ ИНЦИДЕНТНОСТИ (ТОЛЬКО ТЕ ЖЕ ТИПЫ)
    cout << "\n--- АНАЛИЗ ОСОБЫХ ВЕРШИН ПО МАТРИЦЕ ИНЦИДЕНТНОСТИ ---" << endl;

    int* deg_inc = new int[N]();  
    int* has_loop_inc = new int[N](); 

    // Вычисление полных степеней по матрице инцидентности
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (inc[i][j] == -1 || inc[i][j] == 1) {
                deg_inc[i] += 1; 
            }
            else if (inc[i][j] == 2) {
                deg_inc[i] += 2; 
                has_loop_inc[i] = 1;
            }
        }
    }

    // Вывод степеней по матрице инцидентности
    cout << "Степени вершин по матрице инцидентности:" << endl;
    for (int i = 0; i < N; i++) {
        cout << "Вершина " << i << ": полная степень=" << deg_inc[i];
        if (has_loop_inc[i]) {
            cout << " (есть петля)";
        }
        cout << endl;
    }

    // Поиск особых вершин по матрице инцидентности
    found_any = false;
    for (int i = 0; i < N; i++) {
        
        if ((has_loop_inc[i] == 0 && deg_inc[i] == 0) ||
            (has_loop_inc[i] == 1 && deg_inc[i] == 2)) {
            cout << "изолированная (по инцидентности): " << i << endl;
            found_any = true;
        }

        
        if (deg_inc[i] == 1) {
            cout << "концевая (по инцидентности): " << i << endl;
            found_any = true;
        }

        
        int degree_without_loops = deg_inc[i] - 2 * has_loop_inc[i];
        if (degree_without_loops == 2 * (N - 1)) {
            cout << "доминирующая (по инцидентности): " << i << endl;
            found_any = true;
        }
    }

    if (!found_any) {
        cout << "Особых вершин не найдено" << endl;
    }

    // Вывод списка дуг для наглядности
    cout << "\nСписок дуг:" << endl;
    arc_index = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (G[i][j] == 1) {
                cout << "a" << arc_index << ": ";
                if (i == j) {
                    cout << "v" << i << " (петля)";
                }
                else {
                    cout << "v" << i << " → v" << j;
                }
                cout << endl;
                arc_index++;
            }
        }
    }

    // Сравнение результатов
    cout << "\n--- СРАВНЕНИЕ РЕЗУЛЬТАТОВ ---" << endl;
    cout << "Размер графа по матрице смежности: " << size << endl;
    cout << "Размер графа по матрице инцидентности: " << M << endl;

    // Освобождение памяти
    for (int i = 0; i < N; i++) {
        delete[] G[i];
        delete[] inc[i];
    }
    delete[] G;
    delete[] inc;
    delete[] loop;
    delete[] deg;
    delete[] deg_inc;
    delete[] has_loop_inc;

    return 0;
}