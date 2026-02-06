#include "logic_formula.h"
#include <iostream>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    int n, choice;

    cout << "========================================\n";
    cout << "  ÊÀËÜÊÓËßÒÎÐ ËÎÃÈ×ÅÑÊÈÕ ÔÎÐÌÓË\n";
    cout << "========================================\n\n";

    cout << "Ââåäèòå êîëè÷åñòâî ïåðåìåííûõ (n <= 5): ";
    cin >> n;

    if (n < 1 || n > 5) {
        cout << "Îøèáêà: n äîëæíî áûòü îò 1 äî 5\n";
        return 1;
    }

    LogicFormula logic(n);

    cout << "\nÂûáåðèòå ñïîñîá çàäàíèÿ òàáëèöû èñòèííîñòè:\n";
    cout << "1 - Âðó÷íóþ\n";
    cout << "2 - Ñëó÷àéíàÿ ãåíåðàöèÿ\n";
    cout << "Âàø âûáîð: ";
    cin >> choice;

    switch (choice) {
    case 1:
        logic.setTableManually();
        break;
    case 2:
        logic.setTableRandom();
        break;
    default:
        cout << "Îøèáêà: íåâåðíûé âûáîð\n";
        return 1;
    }

    logic.printTable();

    cout << "\n========================================\n";
    cout << "  ÂÛ×ÈÑËÅÍÈß\n";
    cout << "========================================\n";

    string sdnf = logic.buildSDNF();
    string sknf = logic.buildSKNF();
    string mdnf = logic.buildMDNF();

    cout << "\n========================================\n";
    cout << "  ÈÒÎÃÎÂÛÅ ÐÅÇÓËÜÒÀÒÛ\n";
    cout << "========================================\n";
    cout << "ÑÄÍÔ: " << sdnf << endl;
    cout << "ÑÊÍÔ: " << sknf << endl;
    cout << "ÌÄÍÔ: " << mdnf << endl;
    cout << "========================================\n";
    cin.get();
    system("pause");
    return 0;
}