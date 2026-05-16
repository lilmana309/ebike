#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <algorithm> 
#include <cstdlib>   
#include <ctime>     

using namespace std;

struct Posizione {
    double x, y;
};

struct EBike {
    string id;
    Posizione pos;
    int autonomia;
    bool disponibile;
};

Posizione posUtente;

double calcolaDistanza(Posizione p1, Posizione p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

bool comparaBici(const EBike& a, const EBike& b) {
    return calcolaDistanza(posUtente, a.pos) < calcolaDistanza(posUtente, b.pos);
}

int main() {
    srand(time(0));

    vector<EBike> flotta = {
        {"Bike-01", {2.5, 3.0}, 85, true},
        {"Bike-02", {-1.0, 4.2}, 12, true},
        {"Bike-03", {5.0, -2.5}, 100, false},
        {"Bike-04", {0.5, 1.2}, 90, true}
    };

    cout << "noelgts bikes" << endl;
    cout << "drop yo lc fam X e Y: ";
    cin >> posUtente.x >> posUtente.y;

    vector<EBike> disponibili;
    for (int i = 0; i < flotta.size(); i++) {
        if (flotta[i].disponibile) {
            disponibili.push_back(flotta[i]);
        }
    }

    if (disponibili.empty()) {
        cout << "no bike free fn" << endl;
        return 0;
    }

    sort(disponibili.begin(), disponibili.end(), comparaBici);

    cout << "available bikes near your ah:" << endl;
    for (int i = 0; i < disponibili.size(); i++) {
        double d = calcolaDistanza(posUtente, disponibili[i].pos);
        cout << "ID: " << disponibili[i].id 
             << "  Autonomia: " << disponibili[i].autonomia << " km"
             << "  Distanza: " << d << endl;
    }

    string idScelto;
    cout << "put yo id : ";
    cin >> idScelto;

    int idx = -1;
    for (int i = 0; i < flotta.size(); i++) {
        if (flotta[i].id == idScelto && flotta[i].disponibile) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        cout << "that shi fake vro" << endl;
        return 0;
    }

    double km;
    cout << "how much distance ";
    cin >> km;

    if (km > flotta[idx].autonomia) {
        cout << "Autonomia insufficiente!" << endl;
        return 0;
    }

    flotta[idx].disponibile = false;
    
    int ritardo = rand() % 15 + 1;
    double tempo = (km / 20.0) * 60 + ritardo;
    double costo = tempo * 0.20;

    flotta[idx].autonomia -= km; 

    cout << "-summary-" << endl;
    cout << "Minuti totali : " << (tempo) << " min (ritardo: " << ritardo << ")" << endl;
    cout << "Km percorsi: " << km << " km" << endl;
    cout << "Costo finale: " << costo << " EUR" << endl;

    flotta[idx].disponibile = true;
    cout << "La bici " << flotta[idx].id << " e' di nuovo disponibile." << endl;

    return 0;
}