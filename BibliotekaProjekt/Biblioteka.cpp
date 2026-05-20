#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
using namespace std;

// Struktura autora: imie, nazwisko i rok urodzenia
struct Autor {
    string imie;
    string nazwisko;
    int rok_urodzenia;
};

// Ksiazka moze miec wielu autorow wiec trzymamy wektor
struct Ksiazka {
    string tytul;
    string wydawnictwo;
    vector<Autor> autorzy;
    int rok_wydania;
    int liczba_stron;
    double cena;
};

// Globalne listy - tu trzymamy wszystko
vector<Autor> wszyscy_autorzy;
vector<Ksiazka> wszystkie_ksiazki;

// Dodaje autora do globalnej listy
void dodaj_autora(string imie, string nazwisko, int rok) {
    wszyscy_autorzy.push_back({imie, nazwisko, rok});
}

// Szuka autora po imieniu, nazwisku i roku 
int znajdz_autora(string imie, string nazwisko, int rok) {
    for (int i = 0; i < wszyscy_autorzy.size(); i++) {
        if (wszyscy_autorzy[i].imie == imie &&
            wszyscy_autorzy[i].nazwisko == nazwisko &&
            wszyscy_autorzy[i].rok_urodzenia == rok) {
            return i;
        }
    }
    return -1; // nie znaleziono
}

// Glowna funkcja dodawania ksiazki
void dodaj_ksiazke() {
    string tytul, wydawnictwo;
    int rok_wydania, liczba_stron;
    double cena;

    cout << "Tytul: "; 
    getline(cin, tytul);
    cout << "Rok wydania: "; 
    cin >> rok_wydania; 
    cin.ignore();
    cout << "Wydawnictwo: ";
    getline(cin, wydawnictwo);
    cout << "Cena: "; 
    cin >> cena;
    cout << "Liczba stron: "; 
    cin >> liczba_stron; 
    cin.ignore();

    // Tworzymy nowa ksiazke i wypelniamy jej dane
    Ksiazka nowa_ksiazka;
    nowa_ksiazka.tytul = tytul;
    nowa_ksiazka.wydawnictwo = wydawnictwo;
    nowa_ksiazka.rok_wydania = rok_wydania;
    nowa_ksiazka.liczba_stron = liczba_stron;
    nowa_ksiazka.cena = cena;

    cout << "Dodaj autorow ('lista' / 'koniec'):\n";
    while (true) {
        string wejscie;
        cout << "Imie / 'lista' / 'koniec': ";
        getline(cin, wejscie);

        if (wejscie == "koniec") break;

        if (wejscie == "lista") {
            if (wszyscy_autorzy.empty()) {
                cout << "Brak autorow.\n";
                continue;
            }
            // Wypisujemy liste autorow z numerami
            for (int i = 0; i < wszyscy_autorzy.size(); i++) {
                cout << i + 1 << ". " << wszyscy_autorzy[i].imie << " "
                     << wszyscy_autorzy[i].nazwisko << " ("
                     << wszyscy_autorzy[i].rok_urodzenia << ")\n";
            }
            int wybor;
            cout << "Numer autora (0 = anuluj): ";
            cin >> wybor; cin.ignore();
            if (wybor >= 1 && wybor <= wszyscy_autorzy.size()) {
                nowa_ksiazka.autorzy.push_back(wszyscy_autorzy[wybor - 1]);
            }
            continue;
        }

        // Jesli wpisalismy imie -> dodajemy nowego autora
        string imie = wejscie;
        string nazwisko;
        int rok_urodzenia;
        cout << "Nazwisko: "; getline(cin, nazwisko);
        cout << "Rok urodzenia: "; cin >> rok_urodzenia; cin.ignore();

        int idx = znajdz_autora(imie, nazwisko, rok_urodzenia);
        if (idx == -1) {
            dodaj_autora(imie, nazwisko, rok_urodzenia);
            idx = wszyscy_autorzy.size() - 1;
        }
        nowa_ksiazka.autorzy.push_back(wszyscy_autorzy[idx]);
    }

    wszystkie_ksiazki.push_back(nowa_ksiazka);
    cout << "Ksiazka dodana!\n\n";
}

// Pokazuje tylko tytuly ksiazek
void wyswietl_liste_ksiazek() {
    if (wszystkie_ksiazki.empty()) {
        cout << "Brak ksiazek.\n\n";
        return;
    }
    for (int i = 0; i < wszystkie_ksiazki.size(); i++) {
        cout << i + 1 << ". " << wszystkie_ksiazki[i].tytul << "\n";
    }
    cout << "\n";
}

// Pokazuje szczegoly wybranej ksiazki
void szczegoly_ksiazki() {
    if (wszystkie_ksiazki.empty()) {
        cout << "Brak ksiazek\n\n";
        return;
    }
    wyswietl_liste_ksiazek();
    int numer;
    cout << "Numer ksiazki: ";
    cin >> numer; 
    cin.ignore();

    if (numer < 1 || numer > wszystkie_ksiazki.size()) {
        cout << "Nieprawidlowy numer\n\n";
        return;
    }
    Ksiazka& k = wszystkie_ksiazki[numer - 1];
    cout << "\nSZCZEGOLY\n";
    cout << "Tytul: " << k.tytul << "\n";
    cout << "Rok wydania: " << k.rok_wydania << "\n";
    cout << "Wydawnictwo: " << k.wydawnictwo << "\n";
    cout << "Cena: " << k.cena << " zl\n";
    cout << "Strony: " << k.liczba_stron << "\n";
    cout << "Autorzy:\n";
    for (auto& a : k.autorzy) {
        cout << " - " << a.imie << " " << a.nazwisko << " (" << a.rok_urodzenia << ")\n";
    }
    cout << "\n";
}

// Edycja ksiazki - mozna zmienic dane i autorow
void edytuj_ksiazke() {
    if (wszystkie_ksiazki.empty()) {
        cout << "Brak ksiazek.\n\n";
        return;
    }
    wyswietl_liste_ksiazek();
    int numer;
    cout << "Numer ksiazki do edycji: ";
    cin >> numer; 
    cin.ignore();

    if (numer < 1 || numer > wszystkie_ksiazki.size()) {
        cout << "Nieprawidlowy numer.\n\n";
        return;
    }
    Ksiazka& k = wszystkie_ksiazki[numer - 1];

    // Edycja podstawowych danych
    string nowy_tytul;
    cout << "Nowy tytul (pusty = bez zmian): ";
    getline(cin, nowy_tytul);
    if (!nowy_tytul.empty()) k.tytul = nowy_tytul;

    int nowy_rok;
    cout << "Nowy rok (0 = bez zmian): ";
    cin >> nowy_rok;
    if (nowy_rok != 0) k.rok_wydania = nowy_rok;

    string nowe_wydawnictwo;
    cout << "Nowe wydawnictwo (puste = bez zmian): ";
    cin.ignore(); 
    getline(cin, nowe_wydawnictwo);
    if (!nowe_wydawnictwo.empty()) k.wydawnictwo = nowe_wydawnictwo;

    double nowa_cena;
    cout << "Nowa cena (0 = bez zmian): ";
    cin >> nowa_cena;
    if (nowa_cena != 0) k.cena = nowa_cena;

    int nowe_strony;
    cout << "Nowa liczba stron (0 = bez zmian): ";
    cin >> nowe_strony;
    if (nowe_strony != 0) k.liczba_stron = nowe_strony;

    // Teraz edycja autorow - osobne mini-menu
    while (true) {
        cout << "\n AKTUALNI AUTORZY \n";
        if (k.autorzy.empty()) {
            cout << "Brak autorow.\n";
        } else {
            for (int i = 0; i < k.autorzy.size(); i++) {
                cout << i + 1 << ". " << k.autorzy[i].imie << " "
                     << k.autorzy[i].nazwisko << " ("
                     << k.autorzy[i].rok_urodzenia << ")\n";
            }
        }

        cout << "1. Dodaj autora z listy\n";
        cout << "2. Usun autora z ksiazki\n";
        cout << "3. Zakoncz edycje autorow\n";
        cout << "Wybor: ";

        int wybor;
        cin >> wybor;
        cin.ignore();

        if (wybor == 1) {
            if (wszyscy_autorzy.empty()) {
                cout << "Brak autorow w bibliotece.\n";
                continue;
            }
            for (int i = 0; i < wszyscy_autorzy.size(); i++) {
                cout << i + 1 << ". " << wszyscy_autorzy[i].imie << " "
                     << wszyscy_autorzy[i].nazwisko << " ("
                     << wszyscy_autorzy[i].rok_urodzenia << ")\n";
            }

            int idx;
            cout << "Numer autora: ";
            cin >> idx; cin.ignore();

            if (idx >= 1 && idx <= wszyscy_autorzy.size()) {
                Autor& kandydat = wszyscy_autorzy[idx - 1];
                // Sprawdzamy, czy juz nie ma tego autora 
                bool juz_jest = false;
                for (auto& a : k.autorzy) {
                    if (a.imie == kandydat.imie && a.nazwisko == kandydat.nazwisko && a.rok_urodzenia == kandydat.rok_urodzenia) {
                        juz_jest = true;
                        break;
                    }
                }
                if (!juz_jest) {
                    k.autorzy.push_back(kandydat);
                    cout << "Dodano autora.\n";
                } else {
                    cout << "Ten autor juz jest w ksiazce.\n";
                }
            }
        } else if (wybor == 2) {
            if (k.autorzy.empty()) {
                cout << "Brak autorow do usuniecia.\n";
                continue;
            }
            int idx;
            cout << "Numer autora do usuniecia: ";
            cin >> idx; cin.ignore();
            if (idx >= 1 && idx <= k.autorzy.size()) {
                k.autorzy.erase(k.autorzy.begin() + idx - 1);
                cout << "Usunieto autora z ksiazki.\n";
            }
        } else if (wybor == 3) {
            break;
        }
    }
    cout << "Ksiazka zaktualizowana!\n\n";
}

// Zarzadzanie autorami: dodawanie i usuwanie globalne
void zarzadzaj_autorami() {
    while (true) {
        if (wszyscy_autorzy.empty()) {
            cout << "\nBrak autorow.\n";
        } else {
            cout << "\n AUTORZY \n";
            for (int i = 0; i < wszyscy_autorzy.size(); i++) {
                cout << i + 1 << ". " << wszyscy_autorzy[i].imie << " "
                     << wszyscy_autorzy[i].nazwisko << " ("
                     << wszyscy_autorzy[i].rok_urodzenia << ")\n";
            }
        }

        cout << "\n1. Dodaj autora\n";
        cout << "2. Usun autora (globalnie)\n";
        cout << "3. Powrot\n";
        cout << "Wybor: ";

        int wybor;
        cin >> wybor;
        cin.ignore();

        if (wybor == 1) {
            string imie, nazwisko;
            int rok;
            cout << "Imie: "; 
            getline(cin, imie);
            cout << "Nazwisko: "; 
            getline(cin, nazwisko);
            cout << "Rok urodzenia: "; 
            cin >> rok; cin.ignore();
            dodaj_autora(imie, nazwisko, rok);
            cout << "Autor dodany.\n\n";
        } else if (wybor == 2) {
            if (wszyscy_autorzy.empty()) {
                cout << "Brak autorow.\n\n";
                continue;
            }
            int idx;
            cout << "Numer autora do usuniecia: ";
            cin >> idx; cin.ignore();
            if (idx >= 1 && idx <= wszyscy_autorzy.size()) {
                Autor do_usuniecia = wszyscy_autorzy[idx - 1];
                wszyscy_autorzy.erase(wszyscy_autorzy.begin() + idx - 1);

                // Usuwamy tego autora ze wszystkich ksiazek
                for (auto& k : wszystkie_ksiazki) {
                    k.autorzy.erase(
                        remove_if(k.autorzy.begin(), k.autorzy.end(),
                            [&do_usuniecia](const Autor& a) {
                                return a.imie == do_usuniecia.imie &&
                                       a.nazwisko == do_usuniecia.nazwisko &&
                                       a.rok_urodzenia == do_usuniecia.rok_urodzenia;
                            }),
                        k.autorzy.end()
                    );
                }
                cout << "Autor usuniety globalnie.\n\n";
            }
        } else if (wybor == 3) {
            break;
        }
    }
}

// Zapisuje wszystko do pliku "biblioteka.txt"
void zapisz_do_pliku() {
    ofstream plik("biblioteka.txt");
    if (!plik) {
        cout << "Nie udalo sie otworzyc pliku.\n\n";
        return;
    }
    plik << "AUTORZY\n" << wszyscy_autorzy.size() << "\n";
    for (auto& a : wszyscy_autorzy) {
        plik << a.imie << "\n" << a.nazwisko << "\n" << a.rok_urodzenia << "\n";
    }
    plik << "KSIAZKI\n" << wszystkie_ksiazki.size() << "\n";
    for (auto& k : wszystkie_ksiazki) {
        plik << k.tytul << "\n" << k.rok_wydania << "\n" << k.wydawnictwo << "\n"
             << k.cena << "\n" << k.liczba_stron << "\n" << k.autorzy.size() << "\n";
        for (auto& a : k.autorzy) {
            plik << a.imie << "\n" << a.nazwisko << "\n" << a.rok_urodzenia << "\n";
        }
    }
    plik.close();
    cout << "Zapisano do pliku.\n\n";
}

// Wczytuje dane z pliku przy starcie
void wczytaj_z_pliku() {
    ifstream plik("biblioteka.txt");
    if (!plik) {
        cout << "Plik nie istnieje.\n\n";
        return;
    }
    wszyscy_autorzy.clear();
    wszystkie_ksiazki.clear();

    string naglowek;
    getline(plik, naglowek);
    if (naglowek != "AUTORZY") {
        cout << "Bledny format pliku.\n\n";
        return;
    }

    int liczba_autorow;
    plik >> liczba_autorow;
    plik.ignore();

    for (int i = 0; i < liczba_autorow; i++) {
        string imie, nazwisko;
        int rok;
        getline(plik, imie);
        getline(plik, nazwisko);
        plik >> rok;
        plik.ignore();
        dodaj_autora(imie, nazwisko, rok);
    }

    getline(plik, naglowek);
    if (naglowek != "KSIAZKI") {
        cout << "Bledny format pliku.\n\n";
        return;
    }

    int liczba_ksiazek;
    plik >> liczba_ksiazek;
    plik.ignore();

    for (int i = 0; i < liczba_ksiazek; i++) {
        string tytul, wydawnictwo;
        int rok_wydania, liczba_stron, liczba_autorow;
        double cena;
        getline(plik, tytul);
        plik >> rok_wydania; plik.ignore();
        getline(plik, wydawnictwo);
        plik >> cena; plik.ignore();
        plik >> liczba_stron; plik.ignore();
        plik >> liczba_autorow; plik.ignore();

        Ksiazka k;
        k.tytul = tytul;
        k.wydawnictwo = wydawnictwo;
        k.rok_wydania = rok_wydania;
        k.liczba_stron = liczba_stron;
        k.cena = cena;

        for (int j = 0; j < liczba_autorow; j++) {
            string imie, nazwisko;
            int rok;
            getline(plik, imie);
            getline(plik, nazwisko);
            plik >> rok; plik.ignore();
            int idx = znajdz_autora(imie, nazwisko, rok);
            if (idx == -1) {
                dodaj_autora(imie, nazwisko, rok);
                idx = wszyscy_autorzy.size() - 1;
            }
            k.autorzy.push_back(wszyscy_autorzy[idx]);
        }
        wszystkie_ksiazki.push_back(k);
    }
    plik.close();
    cout << "Dane wczytane.\n\n";
}

// Glowna petla programu
int main() {
    wczytaj_z_pliku();
    int wybor;
    while (true) {
        cout << " MENU \n";
        cout << "1. Dodaj ksiazke\n";
        cout << "2. Lista ksiazek\n";
        cout << "3. Zarzadzaj autorami\n";
        cout << "4. Edytuj ksiazke\n";
        cout << "5. Zapisz do pliku\n";
        cout << "6. Szczegoly ksiazki\n";
        cout << "7. Koniec\n";
        cout << "Wybor: ";
        cin >> wybor; cin.ignore();

        if (wybor == 1) {
            dodaj_ksiazke();
        } else if (wybor == 2) {
            wyswietl_liste_ksiazek();
        } else if (wybor == 3) {
            zarzadzaj_autorami();
        } else if (wybor == 4) {
            edytuj_ksiazke();
        } else if (wybor == 5) {
            zapisz_do_pliku();
        } else if (wybor == 6) {
            szczegoly_ksiazki();
        } else if (wybor == 7) {
            cout << "Koniec programu.\n";
            break;
        } else {
            cout << "Nieprawidlowy wybor.\n\n";
        }
    }
    return 0;
}