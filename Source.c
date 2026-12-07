#define _CRT_SECURE_NO_WARNINGS	
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _Item {
	char title[50];
	int quantity;
	float price;
	struct _Item* next;
} Item;

typedef struct _Bill {
	char date[11];			// Format datuma je: "YYYY-MM-DD"
	Item* items;
	struct _Bill* next;
} Bill;

// Prototipovi funkcija
Item* insertItem(Item* head, char* title, int quantity, float price);
Bill* insertBill(Bill* head, Bill* newBill);
Bill* readBill(char* filename);
Bill* readAllBills(char* filename);
Bill* printBills(Bill* head);
Bill* freeBills(Bill* head);
float searchItem(Bill* head, char* title, char* startDate, char* endDate, int* totalQuantity);
int countBills(Bill* head);

// Početak glavne funkcije
int main() {
	Bill* head = readAllBills("racuni.txt");
	if (head == NULL) {
		printf("Nije moguce ucitati racune!\n");
		return 1;
	}
	head = printBills(head);

	char title[50];
	char startDate[11];
	char endDate[11];
	int totalQuantity;
	float totalPrice;

	printf("Unesite naziv artikla: ");
	scanf(" %49[^\n]", title);

	printf("Unesite pocetni datum (YYYY-MM-DD): ");
	scanf("%10s", startDate);

	printf("Unesite zavrsni datum (YYYY-MM-DD): ");
	scanf("%10s", endDate);

	totalPrice = searchItem(head, title, startDate, endDate, &totalQuantity);

	printf("\nUkupna kolicina: %d\n", totalQuantity);
	printf("Ukupno potroseno: %.2f EUR\n", totalPrice);

	printf("Ukupan broj racuna: %d\n", countBills(head));

	head = freeBills(head);
	return 0;
}


// Funkcije:

// Funkcija za umetanje novog artikla u listu artikala
Item* insertItem(Item* head, char* title, int quantity, float price) {
	Item* newItem = (Item*)malloc(sizeof(Item));

	if (newItem == NULL) {
		printf("Greška prilikom alokacije memorije!\n");
		return head;
	}

	strcpy(newItem->title, title);
	newItem->quantity = quantity;
	newItem->price = price;
	newItem->next = NULL;

	if (head == NULL || strcmp(title, head->title) < 0) {
		newItem->next = head;
		return newItem;
	}

	Item* current = head;

	while (current->next != NULL &&
		strcmp(current->next->title, title) < 0) {
		current = current->next;
	}

	newItem->next = current->next;
	current->next = newItem;

	return head;
}

// Funkcija za umetanje novog računa u listu računa
Bill* insertBill(Bill* head, Bill* newBill) {

	if (head == NULL || strcmp(newBill->date, head->date) < 0) {
		newBill->next = head;
		return newBill;
	}

	Bill* temp = head;
	while (temp->next != NULL && strcmp(temp->next->date, newBill->date) < 0) {
		temp = temp->next;
	}
	newBill->next = temp->next;
	temp->next = newBill;
	return head;
}

// Funkcija za čitanje računa iz datoteke
Bill* readBill(char* filename) {
	FILE* fp = fopen(filename, "r");

	if (fp == NULL) {
		printf("Greška prilikom otvaranja datoteke!\n");
		return NULL;
	}

	Bill* newBill = (Bill*)malloc(sizeof(Bill));

	if (newBill == NULL) {
		printf("Greška prilikom alokacije memorije!\n");
		fclose(fp);
		return NULL;
	}

	newBill->items = NULL;
	newBill->next = NULL;

	fgets(newBill->date, sizeof(newBill->date), fp);
	newBill->date[strcspn(newBill->date, "\r\n")] = '\0';

	char line[100];
	char title[50];
	int quantity;
	float price;

	while (fgets(line, sizeof(line), fp) != NULL) {

		if (sscanf(line, " %49[^,], %d, %f",
			title, &quantity, &price) == 3) {

			newBill->items = insertItem(newBill->items, title, quantity, price);
		}
	}
	fclose(fp);
	return newBill;
}

// Funkcija za čitanje svih računa iz datoteke
Bill* readAllBills(char* filename) {
	FILE* fp = fopen(filename, "r");
	if (fp == NULL) {
		printf("Greška prilikom otvaranja datoteke!\n");
		return NULL;
	}
	Bill* head = NULL;
	char line[100];
	char billFilename[50];
	while (fgets(line, sizeof(line), fp) != NULL) {
		if (sscanf(line, " %49s", billFilename) == 1) {
			Bill* newBill = readBill(billFilename);
			if (newBill != NULL) {
				head = insertBill(head, newBill);
			}
		}
	}
	fclose(fp);
	return head;
}

// Funkcija za ispis svih računa
Bill* printBills(Bill* head) {
	Bill* currentBill = head;

	while (currentBill != NULL) {
		printf("\nDatum racuna: %s\n", currentBill->date);

		Item* currentItem = currentBill->items;

		while (currentItem != NULL) {
			printf("%s | Kolicina: %d | Cijena: %.2f\n",
				currentItem->title,
				currentItem->quantity,
				currentItem->price);

			currentItem = currentItem->next;
		}

		currentBill = currentBill->next;
	}

	return head;
}

// Funkcija za oslobađanje memorije zauzete za listu računa i artikala
Bill* freeBills(Bill* head) {
	Bill* currentBill = head;
	while (currentBill != NULL) {
		Item* currentItem = currentBill->items;
		while (currentItem != NULL) {
			Item* tempItem = currentItem;
			currentItem = currentItem->next;
			free(tempItem);
		}
		Bill* tempBill = currentBill;
		currentBill = currentBill->next;
		free(tempBill);
	}
	return NULL;
}

// Funkcija za pretragu artikla po nazivu i datumu
float searchItem(Bill* head, char* title, char* startDate, char* endDate, int* totalQuantity) {
	float totalPrice = 0;
	*totalQuantity = 0;

	Bill* currentBill = head;
	while (currentBill != NULL) {
		if (strcmp(currentBill->date, startDate) >= 0 && strcmp(currentBill->date, endDate) <= 0) {
			Item* currentItem = currentBill->items;
			while (currentItem != NULL) {
				if (strcmp(currentItem->title, title) == 0) {
					totalPrice += currentItem->price * currentItem->quantity;
					*totalQuantity += currentItem->quantity;
				}
				currentItem = currentItem->next;
			}
		}
		currentBill = currentBill->next;
	}

	return totalPrice;
}

// Funkcija za brojanje računa u listi
int countBills(Bill* head) {
	int count = 0;
	Bill* currentBill = head;
	while (currentBill != NULL) {
		count++;
		currentBill = currentBill->next;
	}
	return count;
}