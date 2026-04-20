#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>


int main() {
    srand(time(0)); // inicjalizacja generatora liczb losowych

    int wylosowana = rand() % 100 + 1;
    int zgadywana;
    int proby = 0;
    const int maxProby = 7;
    bool wygrana = false;

    std::cout << "Zgadnij liczbe z zakresu 1-100. Masz 7 prob.\n";

    while (proby < maxProby) {
        std::cout << "Podaj liczbe: ";
        std::cin >> zgadywana;
        proby++;

        if (zgadywana > wylosowana) {
            std::cout << "Za duza!" << std::endl;
        }
        else if (zgadywana < wylosowana) {
            std::cout << "Za mala!" << std::endl;
        }
        else {
            std::cout << "Trafiles!" << std::endl;
            wygrana = true;
            break;
        }
    }

    if (!wygrana) {
        std::cout << "Koniec gry! Nie udalo sie zgadnac liczby."<< std::endl;
        std::cout << "Szukana liczba to: " << wylosowana << std::endl;
    }

    // zapis do pliku
    std::ofstream plik("historia.txt", std::ios::app);
    if (plik.is_open()) {
        plik << "Proby: " << proby
            << ", Wynik: " << (wygrana ? "wygrana" : "przegrana")
            << ", Liczba: " << wylosowana << std::endl;
        plik.close();
    }
    else {
        std::cout << "Nie mozna otworzyc pliku do zapisu!" << std::endl;
    }

    return 0;
}