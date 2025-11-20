#include <vector>
#include <iomanip>
#include <numeric>
#include <iostream>

using namespace std;

class Computer
{
public:
    int id;
    int reloj; // Reloj en segundos

    Computer(int pid, int initTime)
    {
        id = pid;
        reloj = initTime;
    }

    int getTime() const
    {
        return reloj;
    }

    void adjustreloj(int adjustment)
    {
        reloj += adjustment;
    }

    void showTime() const
    {
        cout << "Computadora " << id << " -> reloj: " << reloj << " s" << endl;
    }
};

int main()
{
    cout << "=== Sincronización de relojes usando el algoritmo de Berkeley ===\n"
         << endl;

    // Creamos las computadoras con sus relojes iniciales
    Computer maestro(1, 100); // El reloj del maestro se inicia en 100s
    Computer c2(2, 125);
    Computer c3(3, 87);

    vector<Computer> esclavos = {c2, c3, c4};

    cout << "Tiempos iniciales:\n";
    maestro.showTime();
    for (auto &c : esclavos)
        c.showTime();
    cout << endl;

    // Paso 1: el maestro solicita los tiempos de los otros relojes
    vector<int> differences;
    cout << "Paso 1: El maestro solicita los tiempos actuales de cada computadora.\n";
    for (auto &c : esclavos)
    {
        int diff = c.getTime() - maestro.getTime();
        differences.push_back(diff);
        cout << "Diferencia con C" << c.id << ": " << diff << " s" << endl;
    }

    // Paso 2: el maestro calcula el ajuste promedio
    int sum = accumulate(differences.begin(), differences.end(), 0);
    int avg = sum / (differences.size() + 1); // +1 porque el maestro también se ajusta

    cout << "\nAjuste promedio calculado: " << avg << " segundos.\n";

    // Paso 3: el maestro y los esclavos ajustan sus relojes
    maestro.adjustreloj(avg);
    for (auto &c : esclavos)
    {
        int diff = c.getTime() - maestro.getTime();
        c.adjustreloj(-diff); // sincroniza con el nuevo tiempo del maestro
    }

    cout << "\nTiempos finales sincronizados:\n";
    maestro.showTime();
    for (auto &c : esclavos)
        c.showTime();

    cout << "\nSincronización completada." << endl;
    return 0;
}
