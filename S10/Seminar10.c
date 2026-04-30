#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define max(a,b) (((a) > (b)) ? (a) : (b))

struct StructuraMasina {
	int id;
	int nrUsi;
	float pret;
	char* model;
	char* numeSofer;
	unsigned char serie;
};
typedef struct StructuraMasina Masina;

struct Nod {
	struct Nod* stanga;
	struct Nod* dreapta;
	Masina masina;
};
typedef struct Nod Nod;

Masina citireMasinaDinFisier(FILE* file) {
	Masina m1;
	m1.id = -1;
	char buffer[100];
	char sep[3] = ",\n";

	if (fgets(buffer, 100, file) != NULL) {
		char* aux = strtok(buffer, sep);
		if (aux == NULL) return m1;

		m1.id = atoi(aux);
		m1.nrUsi = atoi(strtok(NULL, sep));
		m1.pret = (float)atof(strtok(NULL, sep));

		aux = strtok(NULL, sep);
		m1.model = malloc(strlen(aux) + 1);
		strcpy_s(m1.model, strlen(aux) + 1, aux);

		aux = strtok(NULL, sep);
		m1.numeSofer = malloc(strlen(aux) + 1);
		strcpy_s(m1.numeSofer, strlen(aux) + 1, aux);

		m1.serie = *strtok(NULL, sep);
	}
	return m1;
}

void afisareMasina(Masina masina) {
	printf("Id: %d\n", masina.id);
	printf("Nr. usi : %d\n", masina.nrUsi);
	printf("Pret: %.2f\n", masina.pret);
	printf("Model: %s\n", masina.model);
	printf("Nume sofer: %s\n", masina.numeSofer);
	printf("Serie: %c\n\n", masina.serie);
}

void adaugaMasinaInArbore(Nod** radacina, Masina masinaNoua) {
	if (*radacina == NULL) {
		Nod* nou = malloc(sizeof(Nod));
		nou->masina = masinaNoua;
		nou->dreapta = NULL;
		nou->stanga = NULL;
		*radacina = nou;
		return;
	}
	if (masinaNoua.id < (*radacina)->masina.id) {
		adaugaMasinaInArbore(&(*radacina)->stanga, masinaNoua);
	}
	else if (masinaNoua.id > (*radacina)->masina.id) {
		adaugaMasinaInArbore(&(*radacina)->dreapta, masinaNoua);
	}
}

void* citireArboreDeMasiniDinFisier(const char* numeFisier) {
	FILE* f = fopen(numeFisier, "r");
	if (!f) {
		printf("Fisierul %s nu a putut fi deschis!\n", numeFisier);
		return NULL;
	}

	Nod* radacina = NULL;
	while (!feof(f)) {
		Masina m = citireMasinaDinFisier(f);
		if (m.id != -1) {
			adaugaMasinaInArbore(&radacina, m);
		}
	}
	fclose(f);
	return radacina;
}

void afisareInordine(Nod* radacina) {
	if (radacina) {
		afisareInordine(radacina->stanga);
		afisareMasina(radacina->masina);
		afisareInordine(radacina->dreapta);
	}
}

void afisarePreordine(Nod* radacina) {
	if (radacina) {
		afisareMasina(radacina->masina);
		afisarePreordine(radacina->stanga);
		afisarePreordine(radacina->dreapta);
	}
}

void afisarePostordine(Nod* radacina) {
	if (radacina) {
		afisarePostordine(radacina->stanga);
		afisarePostordine(radacina->dreapta);
		afisareMasina(radacina->masina);
	}
}

void dezalocareArboreDeMasini(Nod** radacina) {
	if (*radacina) {
		dezalocareArboreDeMasini(&((*radacina)->stanga));
		dezalocareArboreDeMasini(&((*radacina)->dreapta));

		free((*radacina)->masina.model);
		free((*radacina)->masina.numeSofer);
		free(*radacina);
		*radacina = NULL;
	}
}

Masina getMasinaByID(Nod* radacina, int id) {
	Masina m;
	m.id = -1; m.model = NULL; m.numeSofer = NULL; m.nrUsi = 0; m.pret = 0; m.serie = '-';

	if (radacina) {
		if (radacina->masina.id == id) {
			m.id = radacina->masina.id;
			m.nrUsi = radacina->masina.nrUsi;
			m.pret = radacina->masina.pret;
			m.serie = radacina->masina.serie;

			m.model = malloc(strlen(radacina->masina.model) + 1);
			strcpy_s(m.model, strlen(radacina->masina.model) + 1, radacina->masina.model);

			m.numeSofer = malloc(strlen(radacina->masina.numeSofer) + 1);
			strcpy_s(m.numeSofer, strlen(radacina->masina.numeSofer) + 1, radacina->masina.numeSofer);
		}
		else {
			if (radacina->masina.id < id) {
				return getMasinaByID(radacina->dreapta, id);
			}
			else {
				return getMasinaByID(radacina->stanga, id);
			}
		}
	}
	return m;
}

int determinaNumarNoduri(Nod* radacina) {
	if (radacina) {
		int nrNoduriSt = determinaNumarNoduri((radacina->stanga));
		int nrNoduriDr = determinaNumarNoduri((radacina->dreapta));
		return 1 + nrNoduriSt + nrNoduriDr;
	}
	else {
		return 0;
	}
}

int calculeazaInaltimeArbore(Nod* radacina) {
	if (radacina == NULL) return 0;
	else {
		return 1 + max(calculeazaInaltimeArbore(radacina->stanga), calculeazaInaltimeArbore(radacina->dreapta));
	}
}

float calculeazaPretTotal(Nod* radacina) {
	if (radacina) {
		return radacina->masina.pret +
			calculeazaPretTotal(radacina->stanga) +
			calculeazaPretTotal(radacina->dreapta);
	}
	return 0;
}

float calculeazaPretulMasinilorUnuiSofer(Nod* radacina, const char* numeSofer) {
	if (radacina) {
		float pretCurent = 0;
		if (strcmp(radacina->masina.numeSofer, numeSofer) == 0) {
			pretCurent = radacina->masina.pret;
		}
		return pretCurent +
			calculeazaPretulMasinilorUnuiSofer(radacina->stanga, numeSofer) +
			calculeazaPretulMasinilorUnuiSofer(radacina->dreapta, numeSofer);
	}
	return 0;
}

int main() {
	Nod* arbore = citireArboreDeMasiniDinFisier("MasinaMica.txt");

	if (arbore != NULL) {
		printf("=== AFISARE INORDINE ===\n");
		afisareInordine(arbore);

		printf("\n=== DETALII ARBORE ===\n");
		printf("Numar noduri: %d\n", determinaNumarNoduri(arbore));
		printf("Inaltime arbore: %d\n", calculeazaInaltimeArbore(arbore));
		printf("Pret total: %.2f\n", calculeazaPretTotal(arbore));
		printf("Pret masini 'Popescu': %.2f\n", calculeazaPretulMasinilorUnuiSofer(arbore, "Popescu"));

		dezalocareArboreDeMasini(&arbore); 
	}

	return 0;
}