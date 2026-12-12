#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
using namespace std;

class Produs {
private:
    char* denumire;
    float pret;
    int stoc;
    int nrEtichete;
    string* etichete;
    const int id;
    static int contor;

public:
    // ---------- constructor fara parametri ----------
    Produs() : id(contor++) {
        denumire = new char[strlen("ovaz") + 1];
        strcpy(denumire, "ovaz");
        pret = 5;
        stoc = 20;
        nrEtichete = 2;
        etichete = new string[nrEtichete];
        etichete[0] = "albastru";
        etichete[1] = "rosu";
    }

    // ---------- constructor cu parametri  ----------
    Produs(const char* denumire, float pret, int stoc, int nrEtichete, const string* etichete) : id(contor++) {
        if (denumire != nullptr && strlen(denumire) > 0) {
            this->denumire = new char[strlen(denumire) + 1];
            strcpy(this->denumire, denumire);
        }
        else {
            this->denumire = new char[strlen("Necunoscut") + 1];
            strcpy(this->denumire, "Necunoscut");
        }
        this->pret = pret >= 0 ? pret : 0;
        this->stoc = stoc >= 0 ? stoc : 0;
        if (nrEtichete > 0 && etichete != nullptr) {
            this->nrEtichete = nrEtichete;
            this->etichete = new string[nrEtichete];
            for (int i = 0; i < nrEtichete; i++)
                this->etichete[i] = etichete[i];
        }
        else {
            this->nrEtichete = 0;
            this->etichete = nullptr;
        }
    }

    // ---------- constructor de copiere ----------
    Produs(const Produs& p) : id(contor++) {
        denumire = new char[strlen(p.denumire) + 1];
        strcpy(denumire, p.denumire);
        pret = p.pret;
        stoc = p.stoc;
        nrEtichete = p.nrEtichete;
        if (p.etichete != nullptr) {
            etichete = new string[nrEtichete];
            for (int i = 0; i < nrEtichete; i++)
                etichete[i] = p.etichete[i];
        }
        else {
            etichete = nullptr;
        }
    }

    // ---------- operator= ----------
    Produs& operator=(const Produs& p) {
        if (this != &p) {
            delete[] denumire;
            delete[] etichete;
            denumire = new char[strlen(p.denumire) + 1];
            strcpy(denumire, p.denumire);
            pret = p.pret;
            stoc = p.stoc;
            nrEtichete = p.nrEtichete;
            if (p.etichete != nullptr) {
                etichete = new string[nrEtichete];
                for (int i = 0; i < nrEtichete; i++)
                    etichete[i] = p.etichete[i];
            }
            else {
                etichete = nullptr;
            }
        }
        return *this;
    }

    // ---------- destructor ----------
    ~Produs() {
        delete[] denumire;
        delete[] etichete;
    }

    // ---------- getteri ----------
    const char* getDenumire() const { return denumire; }
    float getPret() const { return pret; }
    int getStoc() const { return stoc; }
    int getNrEtichete() const { return nrEtichete; }
    const string* getEtichete() const { return etichete; }

    // ---------- setteri ----------
    void setDenumire(const char* denumire) {
        if (denumire == nullptr || strlen(denumire) == 0)
            return;
        delete[] this->denumire;
        this->denumire = new char[strlen(denumire) + 1];
        strcpy(this->denumire, denumire);
    }
    void setPret(float pret) { if (pret >= 0) this->pret = pret; }
    void setStoc(int stoc) { if (stoc >= 0) this->stoc = stoc; }

    
    void setEtichete(const string* etichete, int nrEtichete) {
        if (etichete == nullptr || nrEtichete <= 0)
            return;
        delete[] this->etichete;
        this->nrEtichete = nrEtichete;
        this->etichete = new string[nrEtichete];
        for (int i = 0; i < nrEtichete; i++)
            this->etichete[i] = etichete[i];
    }

    // ---------- CONSOLA: afisare ----------
    friend ostream& operator<<(ostream& os, const Produs& p) {
        os << "denumire: " << p.denumire << endl
            << "pret: " << p.pret << endl
            << "stoc: " << p.stoc << endl
            << "nr etichete: " << p.nrEtichete << endl
            << "etichete:";
        for (int i = 0; i < p.nrEtichete; i++)
            os << " [" << p.etichete[i] << "]";
        os << endl;
        return os;
    }

    // ---------- CONSOLA: citire  ----------
    friend istream& operator>>(istream& in, Produs& p) {
        char buffer[100];
        cout << "denumire: ";
        in >> ws;
        in.getline(buffer, 100);
        delete[] p.denumire;
        p.denumire = new char[strlen(buffer) + 1];
        strcpy(p.denumire, buffer);
        cout << "pret: ";
        in >> p.pret;
        cout << "stoc: ";
        in >> p.stoc;
        cout << "nr etichete: ";
        in >> p.nrEtichete;
        delete[] p.etichete;
        p.etichete = nullptr;
        if (p.nrEtichete > 0) {
            p.etichete = new string[p.nrEtichete];
            for (int i = 0; i < p.nrEtichete; i++) {
                cout << "eticheta " << i + 1 << ": ";
                in >> ws;
                getline(in, p.etichete[i]);
            }
        }
        return in;
    }

    
    friend ofstream& operator<<(ofstream& os, const Produs& p) {
        os << p.denumire << endl;
        os << p.pret << endl;
        os << p.stoc << endl;
        os << p.nrEtichete << endl;
        for (int i = 0; i < p.nrEtichete; i++)
            os << p.etichete[i] << endl;
        return os;
    }

    friend ifstream& operator>>(ifstream& in, Produs& p) {
        char buffer[100];
        in >> ws;                       // sare peste newline-ul ramas de la citirea anterioara
        in.getline(buffer, 100);        // denumirea poate avea spatii
        delete[] p.denumire;
        p.denumire = new char[strlen(buffer) + 1];
        strcpy(p.denumire, buffer);

        in >> p.pret;
        in >> p.stoc;
        in >> p.nrEtichete;

        delete[] p.etichete;
        p.etichete = nullptr;
        if (p.nrEtichete > 0) {
            p.etichete = new string[p.nrEtichete];
            for (int i = 0; i < p.nrEtichete; i++) {
                in >> ws;
                getline(in, p.etichete[i]);   // eticheta poate avea spatii
            }
        }
        return in;
    }

    
    void scriereBinar(fstream& f) const {
        int l = (int)strlen(denumire);
        f.write((char*)&l, sizeof(l));
        f.write(denumire, l);                       // toate caracterele dintr-un apel
        f.write((char*)&pret, sizeof(pret));
        f.write((char*)&stoc, sizeof(stoc));
        f.write((char*)&nrEtichete, sizeof(nrEtichete));
        for (int i = 0; i < nrEtichete; i++) {
            int l2 = (int)etichete[i].length();
            f.write((char*)&l2, sizeof(l2));
            f.write(etichete[i].c_str(), l2);
        }
    }

    void citireBinar(fstream& f) {
        int l = 0;
        f.read((char*)&l, sizeof(l));
        delete[] denumire;
        denumire = new char[l + 1];
        f.read(denumire, l);
        denumire[l] = '\0';                         
        f.read((char*)&pret, sizeof(pret));
        f.read((char*)&stoc, sizeof(stoc));
        f.read((char*)&nrEtichete, sizeof(nrEtichete));
        delete[] etichete;
        etichete = nullptr;
        if (nrEtichete > 0) {
            etichete = new string[nrEtichete];
            for (int i = 0; i < nrEtichete; i++) {
                int l2 = 0;
                f.read((char*)&l2, sizeof(l2));
                char* aux = new char[l2 + 1];
                f.read(aux, l2);
                aux[l2] = '\0';
                etichete[i] = aux;
                delete[] aux;                   
            }
        }
    }
};
int Produs::contor = 1;


const string etichetaImplicita[] = { "dulciuri" };

class ProdusAlimentar : public Produs {
private:
    string dataExpirare;
    float gramaj;

public:
    ProdusAlimentar() : Produs("Biscuiti", 8.5f, 50, 1, etichetaImplicita) {
        dataExpirare = "05.06.2027";
        gramaj = 200;
    }

    ProdusAlimentar(const char* denumire, float pret, int stoc, int nrEtichete,
        const string* etichete, string dataExpirare, float gramaj)
        : Produs(denumire, pret, stoc, nrEtichete, etichete) {
        this->dataExpirare = dataExpirare;
        this->gramaj = gramaj > 0 ? gramaj : 1;
    }

    ProdusAlimentar(const ProdusAlimentar& p) : Produs(p) {
        dataExpirare = p.dataExpirare;
        gramaj = p.gramaj;
    }

    
    ProdusAlimentar& operator=(const ProdusAlimentar& p) {
        if (this != &p) {
            Produs::operator=(p);
            dataExpirare = p.dataExpirare;
            gramaj = p.gramaj;
        }
        return *this;
    }

    ~ProdusAlimentar() {}

    string getDataExpirare() const { return dataExpirare; }
    float getGramaj() const { return gramaj; }
    void setDataExpirare(string dataExpirare) { this->dataExpirare = dataExpirare; }
    void setGramaj(float gramaj) { if (gramaj > 0) this->gramaj = gramaj; }

    friend ostream& operator<<(ostream& os, const ProdusAlimentar& p) {
        os << (const Produs&)p;
        os << "data expirare: " << p.dataExpirare << endl;     
        os << "gramaj: " << p.gramaj << endl;
        return os;
    }

    friend istream& operator>>(istream& is, ProdusAlimentar& p) {
        is >> (Produs&)p;
        cout << "data expirare: ";
        is >> ws;
        getline(is, p.dataExpirare);
        cout << "gramaj: ";
        is >> p.gramaj;
        return is;
    }

    // ---------- fisier text: baza + campurile noi ----------
    friend ofstream& operator<<(ofstream& ofs, const ProdusAlimentar& p) {
        ofs << (const Produs&)p;                  // alege varianta pentru fisier a bazei
        ofs << p.dataExpirare << endl;
        ofs << p.gramaj << endl;
        return ofs;
    }

    friend ifstream& operator>>(ifstream& ifs, ProdusAlimentar& p) {
        ifs >> (Produs&)p;
        ifs >> ws;
        getline(ifs, p.dataExpirare);
        ifs >> p.gramaj;
        return ifs;
    }

    // ---------- fisier binar: baza + campurile noi ----------
    void scriereBinarAlimentar(fstream& f) const {
        scriereBinar(f);
        int l = (int)dataExpirare.length();
        f.write((char*)&l, sizeof(l));
        f.write(dataExpirare.c_str(), l);
        f.write((char*)&gramaj, sizeof(gramaj));
    }

    void citireBinarAlimentar(fstream& f) {
        citireBinar(f);
        int l = 0;
        f.read((char*)&l, sizeof(l));
        char* aux = new char[l + 1];
        f.read(aux, l);
        aux[l] = '\0';
        dataExpirare = aux;
        delete[] aux;
        f.read((char*)&gramaj, sizeof(gramaj));
    }
};

int main() {
    string et[] = { "lactate", "proaspat bio" };       // eticheta cu spatiu, ca sa testam getline
    ProdusAlimentar pa1("Iaurt grecesc", 12, 20, 2, et, "11.05.2027", 1000);

    // 
    {
        ofstream f("alimentar.txt");
        f << pa1;
    }                                                  // acolada inchide fisierul

    // 
    ProdusAlimentar pa2;
    {
        ifstream fi("alimentar.txt");
        fi >> pa2;
    }
    cout << "Citit din fisier text:" << endl << pa2 << endl;

    {
        fstream fo("alimentar.bin", ios::out | ios::binary);
        pa1.scriereBinarAlimentar(fo);
    }
    ProdusAlimentar pa3;
    {
        fstream fi("alimentar.bin", ios::in | ios::binary);
        pa3.citireBinarAlimentar(fi);
    }
    cout << "Citit din fisier binar:" << endl << pa3 << endl;

    string et2[] = { "bio" };
    Produs lista[2] = { Produs("lapte de vaca", 7.5f, 30, 1, et2), Produs("paine neagra", 4, 15, 2, et) };
    {
        ofstream f("lista.txt");
        f << 2 << endl;
        for (int i = 0; i < 2; i++)
            f << lista[i];
    }
    {
        ifstream fi("lista.txt");
        int n;
        fi >> n;
        Produs* citite = new Produs[n];
        for (int i = 0; i < n; i++)
            fi >> citite[i];
        for (int i = 0; i < n; i++)
            cout << "Produs " << i + 1 << ":" << endl << citite[i];
        delete[] citite;
    }

    
    ProdusAlimentar pa4;
    pa4 = pa1;                                         // operator= din derivata copiaza SI partea din baza
    cout << endl << "dupa pa4 = pa1:" << endl << pa4;
    Produs p5;
    string noi[] = { "x", "y", "z" };
    p5.setEtichete(noi, 3);                            // t
    cout << endl << p5;

    return 0;
}