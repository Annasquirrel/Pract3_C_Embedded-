#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h> //*Для кирилиці

struct node {
    char title[150];
    double price;
    int pages;
    char language[40];
    double weight;
    int year;
    struct node* next;
};

struct node* head = NULL;
struct node* current = NULL;

void printList() {
    struct node* ptr = head;
    int index = 1;
    printf("\nСерія книг про Гаррі Поттера:\n\n");

    while (ptr != NULL) {
        printf("Книга #%d:\n", index++);
        printf("Назва книги:    %s\n", ptr->title);
        printf("Ціна:           %.2f грн\n", ptr->price);
        printf("Число сторінок: %d\n", ptr->pages);
        printf("Мова:           %s\n", ptr->language);
        printf("Вага:           %.1f г\n", ptr->weight);
        printf("Рік видання:    %d\n\n", ptr->year);

        ptr = ptr->next;
    }
}
// Вставка елементу на першу позицію
void insertFirst(const char* title, double price, int pages, const char* language, double weight, int year) {
    // Створення вузла
    struct node* link = (struct node*)malloc(sizeof(struct node));

    strcpy(link->title, title);
    link->price = price;
    link->pages = pages;
    strcpy(link->language, language);
    link->weight = weight;
    link->year = year;

    link->next = head; // Вказати на старий перший елемент
    head = link; // Вказати на новий перший елемент
}

// Видалення першого елементу
struct node* deleteFirst() {
    struct node* tempLink = head; // Збереження посилання на перший елемент
    head = head->next;     // Наступний елемент стає першим
    return tempLink; // Повернення видаленого елементу
}

// Перевірка на порожній список
bool isEmpty() {
    return head == NULL;
}

// Визначення довжини списку
int length() {
    int length = 0;
    struct node* current;
    for (current = head; current != NULL; current = current->next) {
        length++;
    }
    return length;
}

// Розвертання списку у зворотному порядку (Реверсимо його)
void reverse(struct node** head_ref) {
    struct node* prev = NULL;
    struct node* current = *head_ref;
    struct node* next;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    *head_ref = prev;
}

int main() {
    SetConsoleOutputCP(65001);

    insertFirst("Гаррі Поттер і філософський камінь", 180.00, 320, "Українська", 410.0, 2002);
    insertFirst("Гаррі Поттер і Таємна кімната", 290.00, 352, "Українська", 440.0, 2002);
    insertFirst("Гаррі Поттер і в'язень Азкабану", 320.00, 384, "Українська", 475.0, 2002);
    insertFirst("Гаррі Поттер і Келих вогню", 420.00, 672, "Українська", 780.0, 2003);
    insertFirst("Гаррі Поттер і Орден Фенікса", 580.00, 816, "Українська", 920.0, 2003);
    insertFirst("Гаррі Поттер і Напівкровний Принц", 610.00, 576, "Українська", 690.0, 2005);
    insertFirst("Гаррі Поттер і Смертельні реліквії", 750.00, 640, "Українська", 750.0, 2007);

    reverse(&head);
    printList();

    // Очищення списку
    while (!isEmpty()) {
        struct node* temp = deleteFirst();
        free(temp);
    }

    return 0;
}