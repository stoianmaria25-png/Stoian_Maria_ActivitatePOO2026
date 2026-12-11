#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<fstream>
using namespace std;

class Dispozitiv {
public:
	virtual float pretPerMemorie() = 0;
	virtual void afisareDescriere() = 0;
};

class Telefon : public Dispozitiv {
private:
	float rezolutie;
	float memorie;
	string model;
	char* producator;
	float pret;
	int nrAplicatii;
	float* memorieAplicatii;
	const int id;
	static int contor;
public:
	Telefon(float rezolutie, float memorie, string model, const char* producator,
		float pret, int nrAplicatii, const float* memorieAplicatii) :id(contor++) {
		this->rezolutie = rezolutie;
		this->memorie = memorie;
		this->model = model;
		this->producator = new char[strlen(producator) + 1];
		strcpy(this->producator, producator);
		this->pret = pret;
		this->nrAplicatii = nrAplicatii;
		this->memorieAplicatii = new float[nrAplicatii];
		for (int i = 0; i < this->nrAplicatii; i++)
			this->memorieAplicatii[i] = memorieAplicatii[i];
	}
	Telefon() : id(contor++)
	{
		this->rezolutie = 5.3;
		this->memorie = 128;
		this->model = "Iphone 17";
		this->producator = new char[strlen("Apple") + 1];
		strcpy_s(producator, strlen("Apple") + 1, "Apple");
		this->pret = 4000;
		this->nrAplicatii = 5;
		this->memorieAplicatii = new float[this->nrAplicatii];
		this->memorieAplicatii[0] = 2;
		this->memorieAplicatii[1] = 3;
		this->memorieAplicatii[2] = 1.4;
		this->memorieAplicatii[3] = 1.6;
		this->memorieAplicatii[4] = 2.4;


	}

	Telefon(float rezolutie, float memorie) : id(contor++)
	{
		this->rezolutie = rezolutie;
		this->memorie = memorie;
		this->model = "Iphone 17";
		this->producator = new char[strlen("Apple") + 1];
		strcpy_s(producator, strlen("Apple") + 1, "Apple");
		this->pret = 4000;
		this->nrAplicatii = 5;
		this->memorieAplicatii = new float[this->nrAplicatii];
		this->memorieAplicatii[0] = 2;
		this->memorieAplicatii[1] = 3;
		this->memorieAplicatii[2] = 1.4;
		this->memorieAplicatii[3] = 1.6;
		this->memorieAplicatii[4] = 2.4;


	}

	Telefon(const Telefon& t) : id(contor++)
	{
		this->rezolutie = t.rezolutie;
		this->memorie = t.memorie;
		this->model = t.model;
		this->producator = new char[strlen(t.producator) + 1];
		strcpy_s(producator, strlen(t.producator) + 1, t.producator);
		this->pret = t.pret;
		this->nrAplicatii = t.nrAplicatii;
		this->memorieAplicatii = new float[this->nrAplicatii];
		for (int i = 0; i < this->nrAplicatii; i++)
		{
			this->memorieAplicatii[i] = t.memorieAplicatii[i];
		}

	}

	~Telefon()
	{
		delete[] producator;
		delete[] memorieAplicatii;
	}

	Telefon& operator=(const Telefon& t) {
		if (this != &t) {
			this->rezolutie = t.rezolutie;
			this->memorie = t.memorie;
			this->model = t.model;
			if (this->producator != NULL)
				delete[] this->producator;
			this->producator = new char[strlen(t.producator) + 1];
			strcpy_s(producator, strlen(t.producator) + 1, t.producator);
			this->pret = t.pret;
			this->nrAplicatii = t.nrAplicatii;
			if (this->memorieAplicatii != NULL)
				delete[] memorieAplicatii;
			this->memorieAplicatii = new float[this->nrAplicatii];
			for (int i = 0; i < this->nrAplicatii; i++)
			{
				this->memorieAplicatii[i] = t.memorieAplicatii[i];
			}
		}
		return *this;
	}

	float getPret()
	{
		return this->pret;
	}
	void setPret(float pret);


	int getNrAplicatii()
	{
		return this->nrAplicatii;
	}

	char* getProducator()
	{
		return this->producator;
	}

	float getMemorie() const {
		return this->memorie;
	}

	void setProducator(const char* producator)
	{
		delete[] this->producator;
		this->producator = new char[strlen(producator) + 1];
		strcpy_s(this->producator, strlen(producator) + 1, producator);
	}

	Telefon operator+(const Telefon& t) {
		Telefon result = *this;
		result.pret = this->pret + t.pret;
		return result;
	}

	Telefon operator+(float crestere) const {
		Telefon result = *this;
		result.pret = this->pret + crestere;
		return result;
	}
	friend Telefon operator+(float crestere, Telefon t) {
		Telefon result = t;
		t.setPret(t.getPret() + crestere);
		return result;
	}
	explicit operator float()
	{
		float suma = 0;
		if (this->nrAplicatii > 0)
		{
			for (int i = 0; i < this->nrAplicatii; i++)
			{
				suma += this->memorieAplicatii[i];

			}
			return suma / this->nrAplicatii;
		}
		else { return 0; }

	}
	explicit operator int()
	{
		return this->nrAplicatii;
	}
	//post decrementare
	Telefon operator--(int)
	{
		Telefon copie = *this;
		this->pret--;
		return copie;
	}
	//pre decrementare
	Telefon& operator--()
	{
		this->pret--;
		return *this;
	}

	void scrieInFisierBinar(fstream& fis)
	{
		fis.write((char*)&this->rezolutie, sizeof(this->rezolutie));
		fis.write((char*)&this->memorie, sizeof(this->memorie));
		int n;
		n = strlen(this->producator);
		fis.write((char*)&n, sizeof(n));
		for (int i = 0; i < n; i++)
		{
			fis.write((char*)&this->producator[i], sizeof(char));
		}
		n = this->model.size();
		fis.write((char*)&n, sizeof(n));
		for (int i = 0; i < n; i++)
		{
			fis.write((char*)&this->model[i], sizeof(char));
		}
		fis.write((char*)&this->pret, sizeof(this->pret));
		fis.write((char*)&this->nrAplicatii, sizeof(this->nrAplicatii));
		for (int i = 0; i < nrAplicatii; i++)
			fis.write((char*)&this->memorieAplicatii[i], sizeof(float));
	}
	void citireDinFisierBinar(fstream& fis) {
		fis.read((char*)&this->rezolutie, sizeof(this->rezolutie));
		fis.read((char*)&this->memorie, sizeof(this->memorie));
		int n = 0;
		fis.read((char*)&n, sizeof(n));
		if (this->producator != NULL)
			delete[] this->producator;
		this->producator = new char[n + 1];
		for (int i = 0; i < n; i++)
			fis.read((char*)&this->producator[i], sizeof(char));
		this->producator[n] = '\0';
		fis.read((char*)&n, sizeof(n));
		string aux(n, 'a');
		for (int i = 0; i < n; i++)
			fis.read((char*)&aux[i], sizeof(char));
		this->model = aux;
		fis.read((char*)&this->pret, sizeof(this->pret));
		fis.read((char*)&this->nrAplicatii, sizeof(this->nrAplicatii));
		if (this->memorieAplicatii != NULL)
			delete[] this->memorieAplicatii;
		this->memorieAplicatii = new float[nrAplicatii];
		for (int i = 0; i < nrAplicatii; i++)
			fis.read((char*)&this->memorieAplicatii[i], sizeof(float));
	}
	//operatorul <<

	friend ostream& operator<<(ostream& out, const Telefon& actual)
	{
		out << "Id: " << actual.id << endl;
		out << "Producator: " << actual.producator << endl;
		out << "Model: " << actual.model << endl;
		out << "Pret: " << actual.pret << endl;
		out << "Memorie: " << actual.memorie << endl;
		out << "Nr de aplicatii: " << actual.nrAplicatii << endl;
		out << "Memorie aplicatii: ";
		for (int i = 0; i < actual.nrAplicatii - 1; i++)
			out << actual.memorieAplicatii[i] << ", ";
		out << actual.memorieAplicatii[actual.nrAplicatii - 1] << ".";
		out << endl;
		return out;
	}
	//operatorul << fisiere

	friend ofstream& operator<<(ofstream& out, const Telefon& actual)
	{
		out << actual.id << endl;
		out << actual.producator << endl;
		out << actual.pret << endl;
		out << actual.memorie << endl;
		out << actual.nrAplicatii << endl;
		for (int i = 0; i < actual.nrAplicatii - 1; i++)
			out << actual.memorieAplicatii[i] << " ";
		out << actual.memorieAplicatii[actual.nrAplicatii - 1];
		out << endl;
		return out;
	}
	//operator >>
	friend istream& operator>>(istream& in, Telefon& actual)
	{
		cout << "Producator = ";
		char buffer[100];
		in >> buffer;
		if (actual.producator)
			delete[] actual.producator;
		actual.producator = new char[strlen(buffer) + 1];
		strcpy_s(actual.producator, strlen(buffer) + 1, buffer);
		cout << "Pret= ";
		in >> actual.pret;
		cout << "memorie= ";
		in >> actual.memorie;
		cout << "nr aplicatii= ";
		in >> actual.nrAplicatii;
		if (actual.memorieAplicatii)
			delete[] actual.memorieAplicatii;
		actual.memorieAplicatii = new float[actual.nrAplicatii];
		cout << "Memorie fiecare aplicatie: ";
		for (int i = 0; i < actual.nrAplicatii; i++)
			in >> actual.memorieAplicatii[i];
		return in;
	}

	//operator >> fisier
	friend ifstream& operator>>(ifstream& in, Telefon& actual)
	{
		int var;
		char buffer[20];
		in >> var;
		in.getline(buffer, 2);
		in.getline(buffer, 20);
		if (actual.producator != 0)
			delete[] actual.producator;
		actual.producator = new char[strlen(buffer) + 1];
		strcpy_s(actual.producator, strlen(buffer) + 1, buffer);
		in >> actual.pret;
		in >> actual.memorie;
		in >> actual.nrAplicatii;
		if (actual.memorieAplicatii != 0)
			delete[] actual.memorieAplicatii;
		actual.memorieAplicatii = new float[actual.nrAplicatii];
		for (int i = 0; i < actual.nrAplicatii; i++)
			in >> actual.memorieAplicatii[i];
		return in;
	}

	//operator functie
	float operator()()
	{
		if (this->nrAplicatii > 0)
			return this->pret / this->nrAplicatii;
		else
			return 0;
	}

	float operator()(float tva)
	{
		if (this->nrAplicatii > 0)
			return (this->pret + this->pret * tva) / this->nrAplicatii;
		else
			return 0;
	}

	float operator()(int discount)
	{
		if (this->nrAplicatii > 0)
			return (this->pret - (discount / 100.0 * this->pret)) / this->nrAplicatii;
		else
			return 0;
	}

	bool operator==(Telefon t) {
		if (strcmp(this->producator, t.producator) != 0) {
			return false;
		}
		if (this->rezolutie != t.rezolutie) {
			return false;
		}
		if (this->memorie != t.memorie) {
			return false;
		}
		if (this->model != t.model) {
			return false;
		}

		return true;
	}



	void afisareDescriere() {
		cout << "Rezolutie: " << this->rezolutie << "\n";
		cout << "Memorie: " << this->memorie << "\n";
		cout << "Model: " << this->model << "\n";
		cout << "Producator: " << this->producator << "\n";
		cout << "Pret: " << this->pret << "\n";
		cout << "Numar aplicatii: " << this->nrAplicatii << "\n";
		cout << "Memorie ocupata: ";
		for (int i = 0; i < this->nrAplicatii; i++)
			cout << this->memorieAplicatii[i] << "; ";
		cout << endl;
	}

	float calculeazaMemorieOcupata() {
		float sumaMemorie = 0;
		for (int i = 0; i < this->nrAplicatii; i++)
			sumaMemorie += memorieAplicatii[i];
		return sumaMemorie;
	}

	float calculeazaMemorieLibera() {
		return memorie - calculeazaMemorieOcupata();
	}

	void modificaProducator(const char* producatorNou) {
		delete[]this->producator;
		producator = new char[strlen(producatorNou) + 1];
		strcpy_s(producator, strlen(producatorNou) + 1, producatorNou);
	}

	float pretPerMemorie() {
		return this->pret / this->memorie;
	}

	friend class Student;
};

int Telefon::contor = 1000;



float calcularePretTotal(Telefon* v, int nrTelefoane)
{
	float suma = 0;
	for (int i = 0; i < nrTelefoane; i++)
		suma += v[i].getPret();
	return suma;
}
float calculeazaMemorieDisponibila(Telefon* g, int nrTelefoane)
{
	float suma = 0;
	for (int i = 0; i < nrTelefoane; i++)
		suma += g[i].calculeazaMemorieLibera();
	return suma;

}

float calculeazaPretPerAplicatie(Telefon x)
{
	if (x.getNrAplicatii() == 0)
	{
		return 0;
	}
	else
	{
		return x.getPret() / x.getNrAplicatii();
	}
}

void Telefon::setPret(float pret)
{
	this->pret = pret;
}

class Student {
	string nume;
	Telefon telefon;
public:
	Student() {
		nume = "Popescu";
	}
	Student(string nume, Telefon telefon) {
		this->nume = nume;
		this->telefon = telefon;
	}

	string getNume() {
		return this->nume;
	}

	void setNume(string nume) {
		this->nume = nume;
	}

	Telefon getTelefon() {
		return this->telefon;
	}

	void setTelefon(const Telefon& t) {
		this->telefon = t;
	}

	bool poateInstalaAplicatia(float memorieNecesara) {
		return (memorieNecesara <= this->telefon.calculeazaMemorieLibera());
	}

	void afisareInformatii() {
		cout << "\n" << this->nume << " are un telefon cu " << this->telefon.memorie << " Giga memorie" << endl;
	}
	friend ostream& operator<<(ostream& out, const Student& s)
	{
		out << "Nume: " << s.nume << endl;
		out << "Telefon: " << s.telefon << endl;
		return out;
	}

};

class TelefonPliabil : public Telefon {
	int nrPlieri;
	float dimensiuneRedusa;
public:
	TelefonPliabil() :Telefon() {
		this->nrPlieri = 2;
		this->dimensiuneRedusa = 4;
	}
	TelefonPliabil(int nrPlieri, float dimensiuneRedusa) :Telefon(1080, 256) {
		this->nrPlieri = nrPlieri;
		this->dimensiuneRedusa = dimensiuneRedusa;
	}
	TelefonPliabil(int nrPlieri, float dimensiuneRedusa, float rezolutie,
		float memorie, string model, const char* producator,
		float pret, int nrAplicatii, const float* memorieAplicatii) : Telefon(rezolutie, memorie,
			model, producator, pret, nrAplicatii, memorieAplicatii) {
		this->nrPlieri = nrPlieri;
		this->dimensiuneRedusa = dimensiuneRedusa;
	}
	TelefonPliabil(const TelefonPliabil& tp) :Telefon(tp) {
		this->nrPlieri = tp.nrPlieri;
		this->dimensiuneRedusa = tp.dimensiuneRedusa;
	}
	TelefonPliabil& operator=(const TelefonPliabil& tp) {
		if (this != &tp) {
			(Telefon&)*this = (Telefon&)tp;
			//Telefon::operator=(tp);
			this->nrPlieri = tp.nrPlieri;
			this->dimensiuneRedusa = tp.dimensiuneRedusa;
		}
		return *this;
	}
	~TelefonPliabil() {

	}
	friend ostream& operator<<(ostream& out, const TelefonPliabil& tp)
	{
		out << (Telefon)tp;
		out << "Nr plieri: " << tp.nrPlieri << endl;
		out << "Dimensiune: " << tp.dimensiuneRedusa << endl;
		out << endl;
		return out;
	}
	friend ofstream& operator<<(ofstream& out, const TelefonPliabil& tp)
	{
		out << (Telefon)tp;
		out << tp.nrPlieri << endl;
		out << tp.dimensiuneRedusa << endl;
		return out;
	}

	friend istream& operator>>(istream& in, TelefonPliabil& tp)
	{
		cout << "Telefon: ";
		in >> (Telefon&)tp;
		cout << "Nr plieri: ";
		in >> tp.nrPlieri;
		cout << "Dimensiune: ";
		in >> tp.dimensiuneRedusa;
		return in;

	}
	friend ifstream& operator>>(ifstream& in, TelefonPliabil& tp)
	{
		in >> (Telefon&)tp;
		in >> tp.nrPlieri;
		in >> tp.dimensiuneRedusa;
		return in;

	}
	int getNrPlieri()
	{
		return this->nrPlieri;
	}
	void setNrPlieri(int nrPlieri)
	{
		if (nrPlieri >= 0)
			this->nrPlieri = nrPlieri;
		else this->nrPlieri = 0;
	}
	operator int()
	{
		return this->nrPlieri;
	}

	float calculeazaDimensiuneExtinsa()
	{
		return this->dimensiuneRedusa * (this->nrPlieri + 1);
	}
	bool operator>=(const TelefonPliabil& tp)
	{

		return (this->nrPlieri >= tp.nrPlieri);
	}
	static void citireVectorTelefoane(const char* filename, int& numarTelefoane, TelefonPliabil** tp)
	{
		ifstream fisier(filename, ios::in);
		numarTelefoane = 0;
		while (!fisier.eof())
		{
			numarTelefoane += 1;
			TelefonPliabil* aux = new TelefonPliabil[numarTelefoane];
			for (int i = 0; i < numarTelefoane - 1; i++)
			{
				aux[i] = (*tp)[i];
			}
			fisier >> aux[numarTelefoane - 1];
			if (*tp)
				delete[] * tp;
			*tp = aux;
		}

		fisier.close();
	}

	float pretPerMemorie() {
		return (this->getPret() + 10 * this->nrPlieri) / (this->getMemorie());
	}

	void afisareDescriere() {
		cout << "Telefon pliabil: " << this->nrPlieri << ' ' << this->dimensiuneRedusa << '\n';
	}
};

void afiseazaPretPerMemorie(Dispozitiv* p) {
	cout << "pretul per memorie este de: " << p->pretPerMemorie() << '\n';
}

class Smartphone : public Telefon {
private:
	float reducere;
public:
	Smartphone(float reducere) :
		Telefon(500, 16.0, "Vechi", "Huawei", 4000, 3, new float[3] {1, 2, 3})
	{
		this->reducere = reducere;
	}

	float pretPerMemorie() {
		return (this->getPret() - this->reducere) / (this->getMemorie());
	}

	void afisareDescriere() {
		cout << "Smartphone, redus cu: " << this->reducere << '\n';
	}
};

class Corporatist {
private:
	int nrDispozitive;
	Dispozitiv** dispozitive;
public:
	Corporatist() {
		nrDispozitive = 0;
		dispozitive = NULL;
	}

	Corporatist operator+=(Dispozitiv* tlf) {
		this->nrDispozitive++;
		Dispozitiv** aux = new Dispozitiv * [this->nrDispozitive];

		for (int i = 0; i < this->nrDispozitive - 1; i++)
			aux[i] = this->dispozitive[i];

		aux[this->nrDispozitive - 1] = tlf;

		if (this->nrDispozitive != NULL)
			delete[] this->dispozitive;

		this->dispozitive = aux;

		return *this;
	}

	void afiseazaInventar() {
		cout << nrDispozitive << '\n';

		for (int i = 0; i < this->nrDispozitive; i++) {
			cout << i + 1 << ' ';
			this->dispozitive[i]->afisareDescriere();
			cout << '\n';
		}

		cout << '\n';
	}
};

class Laptop : public Dispozitiv {
private:
	int nrTaste;
	float dimensiuneEcran;
public:
	Laptop() {
		this->nrTaste = 94;
		this->dimensiuneEcran = 16.0;
	}

	float pretPerMemorie() {
		return 0.75f;
	}
	void afisareDescriere() {
		cout << "Laptop: " << nrTaste << ' ' << dimensiuneEcran << '\n';
	}
};

void main() {
	Telefon* p1 = new Telefon(380, 16.0, "Nou", "Apple", 4000, 2, new float[2] {3, 2});
	Telefon* p2 = new TelefonPliabil(2, 6.5, 380, 16, "Pliabil", "Samsung", 4000, 2, new float[2] {4, 3});
	Telefon* p3 = new Smartphone(1000);

	//afiseazaPretPerMemorie(p1);
	//afiseazaPretPerMemorie(p2);
	//afiseazaPretPerMemorie(p3);

	Dispozitiv* d = new Smartphone(375);

	Corporatist c;
	c += p1;
	c += p2;
	c += p3;
	c += d;
	c += new Laptop();

	p2->afisareDescriere();

	c.afiseazaInventar();

}