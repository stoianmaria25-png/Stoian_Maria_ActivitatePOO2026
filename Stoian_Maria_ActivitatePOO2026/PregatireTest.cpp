#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <cstring>
using namespace std;

class CartelaTransport {
private:
    static int contor;                 
    static float valoareMinCalatorie;  

    const string serieCartela;        
    string numePosesor;
    char* producatorCartela;
    int nrZileUtilizare;
    float sumaPortofel;
    int nrCalatorii;
    float* valoriCalatorii;

public:
    // 1. constructor fara parametri 
    CartelaTransport() : serieCartela("CT" + to_string(++contor)) {
        numePosesor = "Necunoscut";
        producatorCartela = new char[strlen("Necunoscut") + 1];
        strcpy(producatorCartela, "Necunoscut");
        nrZileUtilizare = 1;
        sumaPortofel = 0;
        nrCalatorii = 0;
        valoriCalatorii = nullptr;
    }

    // ---------- 2. constructor cu parametri (cu validari) ----------
    CartelaTransport(string numePosesor, float sumaPortofel,
        const float* valoriCalatorii, int nrCalatorii)
        : serieCartela("CT" + to_string(++contor)) {
        this->numePosesor = numePosesor.empty() ? string("Necunoscut") : numePosesor;
        this->sumaPortofel = sumaPortofel >= 0 ? sumaPortofel : 0;

        producatorCartela = new char[strlen("Necunoscut") + 1];
        strcpy(producatorCartela, "Necunoscut");
        nrZileUtilizare = 1;

        // vectorul e acceptat doar daca toate valorile respecta minimul
        bool ok = nrCalatorii > 0 && valoriCalatorii != nullptr;
        for (int i = 0; ok && i < nrCalatorii; i++)
            if (valoriCalatorii[i] < valoareMinCalatorie)
                ok = false;
        if (ok) {
            this->nrCalatorii = nrCalatorii;
            this->valoriCalatorii = new float[nrCalatorii];
            for (int i = 0; i < nrCalatorii; i++)
                this->valoriCalatorii[i] = valoriCalatorii[i];
        }
        else {
            this->nrCalatorii = 0;
            this->valoriCalatorii = nullptr;
        }
    }

    // ---------- 3. destructor ----------
    ~CartelaTransport() {
        delete[] producatorCartela;
        delete[] valoriCalatorii;
    }

    // ---------- 4. getteri si setteri (numePosesor, valoriCalatorii) ----------
    string getNumePosesor() const { return numePosesor; }
    const float* getValoriCalatorii() const { return valoriCalatorii; }
    int getNrCalatorii() const { return nrCalatorii; }     // necesar ca sa putem parcurge vectorul

    void setNumePosesor(string numePosesor) {
        if (numePosesor.length() >= 3)
            this->numePosesor = numePosesor;
    }

    void setValoriCalatorii(const float* valoriNoi, int nrNou) {
        if (valoriNoi == nullptr || nrNou <= 0)
            return;
        for (int i = 0; i < nrNou; i++)
            if (valoriNoi[i] < valoareMinCalatorie)
                return;
        delete[] valoriCalatorii;
        nrCalatorii = nrNou;
        valoriCalatorii = new float[nrCalatorii];
        for (int i = 0; i < nrCalatorii; i++)
            valoriCalatorii[i] = valoriNoi[i];
    }

    //  5. constructor de copiere 
    CartelaTransport(const CartelaTransport& c) : serieCartela("CT" + to_string(++contor)) {
        numePosesor = c.numePosesor;
        producatorCartela = new char[strlen(c.producatorCartela) + 1];
        strcpy(producatorCartela, c.producatorCartela);
        nrZileUtilizare = c.nrZileUtilizare;
        sumaPortofel = c.sumaPortofel;
        nrCalatorii = c.nrCalatorii;
        if (c.valoriCalatorii != nullptr) {
            valoriCalatorii = new float[nrCalatorii];
            for (int i = 0; i < nrCalatorii; i++)
                valoriCalatorii[i] = c.valoriCalatorii[i];
        }
        else {
            valoriCalatorii = nullptr;
        }
    }

    //  6. operator= 
    CartelaTransport& operator=(const CartelaTransport& c) {
        if (this != &c) {
            delete[] producatorCartela;
            delete[] valoriCalatorii;

            numePosesor = c.numePosesor;
            producatorCartela = new char[strlen(c.producatorCartela) + 1];
            strcpy(producatorCartela, c.producatorCartela);
            nrZileUtilizare = c.nrZileUtilizare;
            sumaPortofel = c.sumaPortofel;
            nrCalatorii = c.nrCalatorii;
            if (c.valoriCalatorii != nullptr) {
                valoriCalatorii = new float[nrCalatorii];
                for (int i = 0; i < nrCalatorii; i++)
                    valoriCalatorii[i] = c.valoriCalatorii[i];
            }
            else {
                valoriCalatorii = nullptr;
            }
            // serieCartela este const, nu se copiaza
        }
        return *this;
    }

    // 7. operator<< 
    friend ostream& operator<<(ostream& out, const CartelaTransport& c) {
        out << "Serie: " << c.serieCartela << endl;
        out << "Posesor: " << c.numePosesor << endl;
        out << "Producator: " << c.producatorCartela << endl;
        out << "Zile utilizare: " << c.nrZileUtilizare << endl;
        out << "Suma portofel: " << c.sumaPortofel << endl;
        out << "Nr calatorii: " << c.nrCalatorii << endl;
        out << "Valori calatorii:";
        for (int i = 0; i < c.nrCalatorii; i++)
            out << " " << c.valoriCalatorii[i];
        out << endl;
        return out;
    }

    // 7. operator>> 
    friend istream& operator>>(istream& in, CartelaTransport& c) {
        cout << "Nume posesor: ";
        in >> ws;
        string nume;
        getline(in, nume);
        if (nume.length() >= 3)
            c.numePosesor = nume;

        cout << "Producator: ";
        char buffer[100];
        in.getline(buffer, 100);
        if (strlen(buffer) > 0) {
            delete[] c.producatorCartela;
            c.producatorCartela = new char[strlen(buffer) + 1];
            strcpy(c.producatorCartela, buffer);
        }

        cout << "Zile utilizare: ";
        int zile;
        in >> zile;
        if (zile > 0)
            c.nrZileUtilizare = zile;

        cout << "Suma portofel: ";
        float suma;
        in >> suma;
        if (suma >= 0)
            c.sumaPortofel = suma;

        cout << "Nr calatorii: ";
        int n;
        in >> n;
        if (n >= 0) {
            float* temp = n > 0 ? new float[n] : nullptr;
            bool ok = true;
            for (int i = 0; i < n; i++) {
                cout << "Valoare calatorie " << i + 1 << ": ";
                in >> temp[i];
                if (temp[i] < CartelaTransport::valoareMinCalatorie)
                    ok = false;
            }
            if (ok) {
                delete[] c.valoriCalatorii;
                c.valoriCalatorii = temp;
                c.nrCalatorii = n;
            }
            else {
                delete[] temp;
            }
        }
        return in;
    }

    // 8. operator+=
    CartelaTransport& operator+=(float valoare) {
        if (valoare >= valoareMinCalatorie && valoare <= sumaPortofel) {
            float* nou = new float[nrCalatorii + 1];
            for (int i = 0; i < nrCalatorii; i++)
                nou[i] = valoriCalatorii[i];
            nou[nrCalatorii] = valoare;
            delete[] valoriCalatorii;
            valoriCalatorii = nou;
            nrCalatorii++;
            sumaPortofel -= valoare;
        }
        return *this;
    }

    //  9. operator>
    bool operator>(const CartelaTransport& c) const {
        float suma1 = 0, suma2 = 0;
        for (int i = 0; i < nrCalatorii; i++)
            suma1 += valoriCalatorii[i];
        for (int i = 0; i < c.nrCalatorii; i++)
            suma2 += c.valoriCalatorii[i];
        return suma1 > suma2;
    }

    // 10. medieSumaPeZi 
    float medieSumaPeZi() const {
        if (nrZileUtilizare <= 0)
            return 0;
        float suma = 0;
        for (int i = 0; i < nrCalatorii; i++)
            suma += valoriCalatorii[i];
        return suma / nrZileUtilizare;
    }
};

// definirea atributelor statice, in afara clasei
int CartelaTransport::contor = 0;
float CartelaTransport::valoareMinCalatorie = 2.5f;

int main() {
    float valori[] = { 3, 4.5f, 6 };

    // 1. constructor fara parametri
    CartelaTransport c0;
    cout << "--- c0 ---" << endl << c0;

    // 2. constructor cu parametri
    CartelaTransport c1("Maria Stoian", 50, valori, 3);
    cout << "--- c1 ---" << endl << c1;

    // 4. getteri si setteri
    c1.setNumePosesor("Maria S");
    cout << "Posesor: " << c1.getNumePosesor() << ", nr calatorii: " << c1.getNrCalatorii()
        << ", prima valoare: " << c1.getValoriCalatorii()[0] << endl;
    float noi[] = { 3, 3, 3, 3 };
    c1.setValoriCalatorii(noi, 4);

    // 5. constructor de copiere
    CartelaTransport c2(c1);
    cout << "--- c2 (copie) ---" << endl << c2;

    // 6. operator=
    c0 = c1;
    cout << "--- c0 = c1 ---" << endl << c0;

    // 8. operator+=
    c1 += 10;
    c1 += 1;           // sub minim, nu se efectueaza
    c1 += 1000;        // mai mult decat in portofel, nu se efectueaza
    cout << "--- c1 dupa += ---" << endl << c1;

    // 9. operator>
    cout << "c1 > c2: " << (c1 > c2) << endl;
    cout << "c2 > c1: " << (c2 > c1) << endl;

    // 10. medieSumaPeZi
    cout << "Medie pe zi c1: " << c1.medieSumaPeZi() << endl;

    // 7. operator>>
    CartelaTransport c3;
    cin >> c3;
    cout << "--- c3 ---" << endl << c3;
    cout << "Medie pe zi c3: " << c3.medieSumaPeZi() << endl;

    return 0;
}