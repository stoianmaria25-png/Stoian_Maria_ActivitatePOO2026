#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class Sejur {
private:
    const int id;               
    char* destinatie;
    float pretBaza;
    int nrExcursiiOptionale;
    float* pretExcursie;     
    int nrZile;                   
    bool masaInclusa;             

public:
    
    Sejur(int id) : id(id > 0 ? id : 1) {
        destinatie = new char[strlen("Necunoscuta") + 1];
        strcpy(destinatie, "Necunoscuta");
        pretBaza = 0;
        nrExcursiiOptionale = 0;
        pretExcursie = nullptr;
        nrZile = 1;
        masaInclusa = false;
    }

    
    int getNrZile() const { return nrZile; }
    bool getMasaInclusa() const { return masaInclusa; }

    void setNrZile(int nrZile) {
        if (nrZile > 0)
            this->nrZile = nrZile;
    }
    void setMasaInclusa(bool masaInclusa) {
        this->masaInclusa = masaInclusa;
    }

    
    Sejur(int id, const char* destinatie, float pretBaza, int nrExcursiiOptionale,
        const float* pretExcursie, int nrZile, bool masaInclusa) : id(id > 0 ? id : 1) {
        if (destinatie != nullptr && strlen(destinatie) > 0) {
            this->destinatie = new char[strlen(destinatie) + 1];
            strcpy(this->destinatie, destinatie);
        }
        else {
            this->destinatie = new char[strlen("Necunoscuta") + 1];
            strcpy(this->destinatie, "Necunoscuta");
        }
        this->pretBaza = pretBaza >= 0 ? pretBaza : 0;

        bool ok = nrExcursiiOptionale > 0 && pretExcursie != nullptr;
        for (int i = 0; ok && i < nrExcursiiOptionale; i++)
            if (pretExcursie[i] <= 0)
                ok = false;
        if (ok) {
            this->nrExcursiiOptionale = nrExcursiiOptionale;
            this->pretExcursie = new float[nrExcursiiOptionale];
            for (int i = 0; i < nrExcursiiOptionale; i++)
                this->pretExcursie[i] = pretExcursie[i];
        }
        else {
            this->nrExcursiiOptionale = 0;
            this->pretExcursie = nullptr;
        }

        this->nrZile = nrZile > 0 ? nrZile : 1;
        this->masaInclusa = masaInclusa;
    }

    
    ~Sejur() {
        delete[] destinatie;
        delete[] pretExcursie;
    }

  
    int getNrMaximExcursii(float bugetMaximSejur) const {
        float ramas = bugetMaximSejur - pretBaza;       // cat ramane dupa pretul de baza
        if (ramas <= 0 || nrExcursiiOptionale == 0)
            return 0;

        // lucram pe o copie sortata crescator, ca sa nu modificam vectorul sejurului
        float* copie = new float[nrExcursiiOptionale];
        for (int i = 0; i < nrExcursiiOptionale; i++)
            copie[i] = pretExcursie[i];
        for (int i = 0; i < nrExcursiiOptionale - 1; i++)
            for (int j = i + 1; j < nrExcursiiOptionale; j++)
                if (copie[i] > copie[j]) {
                    float aux = copie[i];
                    copie[i] = copie[j];
                    copie[j] = aux;
                }

        // luam cele mai ieftine excursii cat timp mai incap in buget
        int numar = 0;
        float suma = 0;
        for (int i = 0; i < nrExcursiiOptionale; i++) {
            if (suma + copie[i] <= ramas) {
                suma += copie[i];
                numar++;
            }
            else {
                break;
            }
        }
        delete[] copie;
        return numar;
    }

    //  constructor de copiere 
    Sejur(const Sejur& s) : id(s.id) {
        destinatie = new char[strlen(s.destinatie) + 1];
        strcpy(destinatie, s.destinatie);
        pretBaza = s.pretBaza;
        nrExcursiiOptionale = s.nrExcursiiOptionale;
        nrZile = s.nrZile;
        masaInclusa = s.masaInclusa;
        if (s.pretExcursie != nullptr) {
            pretExcursie = new float[nrExcursiiOptionale];
            for (int i = 0; i < nrExcursiiOptionale; i++)
                pretExcursie[i] = s.pretExcursie[i];
        }
        else {
            pretExcursie = nullptr;
        }
    }

    // operator= 
    Sejur& operator=(const Sejur& s) {
        if (this != &s) {
            delete[] destinatie;
            delete[] pretExcursie;

            destinatie = new char[strlen(s.destinatie) + 1];
            strcpy(destinatie, s.destinatie);
            pretBaza = s.pretBaza;
            nrExcursiiOptionale = s.nrExcursiiOptionale;
            nrZile = s.nrZile;
            masaInclusa = s.masaInclusa;
            if (s.pretExcursie != nullptr) {
                pretExcursie = new float[nrExcursiiOptionale];
                for (int i = 0; i < nrExcursiiOptionale; i++)
                    pretExcursie[i] = s.pretExcursie[i];
            }
            else {
                pretExcursie = nullptr;
            }
            // id este const, nu se copiaza
        }
        return *this;
    }

    
    operator float() const {
        float total = pretBaza;
        for (int i = 0; i < nrExcursiiOptionale; i++)
            total += pretExcursie[i];
        return total;
    }

   
    friend ostream& operator<<(ostream& out, const Sejur& s) {
        out << s.id << ", " << s.destinatie << ", " << s.pretBaza << ", "
            << s.nrZile << ", " << s.masaInclusa << ", " << s.nrExcursiiOptionale;
        for (int i = 0; i < s.nrExcursiiOptionale; i++)
            out << ", " << s.pretExcursie[i];
        return out;
    }

    
    friend istream& operator>>(istream& in, Sejur& s) {
        char buffer[100];
        cout << "Destinatie: ";
        in >> ws;
        in.getline(buffer, 100);
        if (strlen(buffer) > 0) {
            delete[] s.destinatie;
            s.destinatie = new char[strlen(buffer) + 1];
            strcpy(s.destinatie, buffer);
        }
        cout << "Pret baza: ";
        float pret;
        in >> pret;
        if (pret >= 0)
            s.pretBaza = pret;
        cout << "Nr zile: ";
        int zile;
        in >> zile;
        if (zile > 0)
            s.nrZile = zile;
        cout << "Masa inclusa (0/1): ";
        int masa;
        in >> masa;
        s.masaInclusa = (masa != 0);

        cout << "Nr excursii optionale: ";
        int n;
        in >> n;
        delete[] s.pretExcursie;
        s.pretExcursie = nullptr;
        s.nrExcursiiOptionale = 0;
        if (n > 0) {
            s.pretExcursie = new float[n];
            s.nrExcursiiOptionale = n;
            for (int i = 0; i < n; i++) {
                cout << "Pret excursie " << i + 1 << ": ";
                in >> s.pretExcursie[i];
                if (s.pretExcursie[i] <= 0)
                    s.pretExcursie[i] = 1;       // valoare implicita pentru pret invalid
            }
        }
        return in;
    }

    
    Sejur operator--(int) {
        Sejur copie(*this);                      // returnam starea de dinainte
        if (nrExcursiiOptionale > 0) {
            float minim = pretExcursie[0];
            for (int i = 1; i < nrExcursiiOptionale; i++)
                if (pretExcursie[i] < minim)
                    minim = pretExcursie[i];

            int ramase = 0;
            for (int i = 0; i < nrExcursiiOptionale; i++)
                if (pretExcursie[i] != minim)
                    ramase++;

            float* nou = nullptr;
            if (ramase > 0) {
                nou = new float[ramase];
                int k = 0;
                for (int i = 0; i < nrExcursiiOptionale; i++)
                    if (pretExcursie[i] != minim)
                        nou[k++] = pretExcursie[i];
            }
            delete[] pretExcursie;
            pretExcursie = nou;
            nrExcursiiOptionale = ramase;
        }
        return copie;
    }

    
    bool operator<(float valoare) const {
        float maxim = 0;
        for (int i = 0; i < nrExcursiiOptionale; i++)
            if (pretExcursie[i] > maxim)
                maxim = pretExcursie[i];
        return maxim < valoare;
    }


    friend bool operator<=(float valoare, const Sejur& s) {
        float maxim = 0;
        for (int i = 0; i < s.nrExcursiiOptionale; i++)
            if (s.pretExcursie[i] > maxim)
                maxim = s.pretExcursie[i];
        return valoare <= maxim;
    }
};

int main() {
    float preturi[] = { 50, 20, 80, 20 };

    // constructor cu un parametru
    Sejur s0(5);
    cout << "s0: " << s0 << endl;
    s0.setNrZile(7);
    s0.setMasaInclusa(true);
    cout << "s0 zile=" << s0.getNrZile() << " masa=" << s0.getMasaInclusa() << endl;

    // constructor cu toti parametrii
    Sejur s1(1, "Paris", 500, 4, preturi, 5, true);
    cout << "s1: " << s1 << endl;

    // getNrMaximExcursii: ramas 700-500=200 -> 20+20+50 = 90, +80 = 170 -> 4 excursii
    cout << "Max excursii cu 700: " << s1.getNrMaximExcursii(700) << endl;
    cout << "Max excursii cu 560: " << s1.getNrMaximExcursii(560) << endl;
    cout << "Max excursii cu 400: " << s1.getNrMaximExcursii(400) << endl;

    // constructor de copiere
    Sejur s2(s1);
    cout << "s2 (copie): " << s2 << endl;

    // operator=
    s0 = s1;
    cout << "s0 = s1: " << s0 << endl;

    // operator float
    cout << "Cost total s1: " << (float)s1 << endl;

    // operator--
    Sejur vechi = s1--;
    cout << "vechi: " << vechi << endl;
    cout << "s1 dupa --: " << s1 << endl;

    
    cout << "s1 < 100: " << (s1 < 100.0f) << endl;
    cout << "s1 < 50: " << (s1 < 50.0f) << endl;
    cout << "50 <= s1: " << (50.0f <= s1) << endl;
    cout << "100 <= s1: " << (100.0f <= s1) << endl;

    // operator>>
    Sejur s3(9);
    cin >> s3;
    cout << "s3: " << s3 << endl;

    return 0;
}