```                                                         ▄ ▄                                                                
  ▄▄▄                                      ▄   ▄▄▄▄       ▄▄█▄█                     ▄▄▄  ▄▄                                 ▄▄ 
 █▀██  ██  ██▀▀  █▄                        ▀██████▀      ██▀█▀██▄  █▄              ██▀▀█▄ ██                                ██ 
   ██  ██  ██ ▀▀▄██▄      ▀▀                 ██          ▀███ █ ▀  ██              ██ ▄█▀ ██       ▄           ▄▄           ██ 
   ██  ██  ██ ██ ██ ▄▀▀█▄ ██  ▀█▄ █▄ ██▀     ██     ▄▀▀█▄  ▀███▄   ████▄ ▄▀▀█▄     ██▀▀█▄ ██ ▄▀▀█▄ ████▄ ▄███▀ ██ ▄█▀ ▄▀▀█▄ ██ 
   ██▄ ██▄ ██ ██ ██ ▄█▀██ ██   ██▄██▄██      ██     ▄█▀██▄  █ ██▄  ██ ██ ▄█▀██   ▄ ██  ▄█ ██ ▄█▀██ ██ ██ ██    ████   ▄█▀██    
   ▀████▀███▀▄██▄██▄▀█▄██▄██    ▀██▀██▀      ▀█████▄▀█▄██▀██████▀ ▄██ ██▄▀█▄██   ▀██████▀▄██▄▀█▄██▄██ ▀█▄▀███▄▄██ ▀█▄▄▀█▄██ ██ 
                          ██                                █ █                                                                
                        ▀▀▀                                                                                                    
``` 

Konsolowe kasyno napisane w C++17. Gracz zaczyna z saldem **1000 zł** i może zagrać w **ruletkę europejską** oraz **blackjacka**. Gra działa w terminalu, karty i koło ruletki są rysowane znakami tekstowymi.

## Funkcjonalność

- menu główne z wyborem gry i podglądem aktualnego salda,
- **ruletka europejska** (jedno zero): zakłady na liczbę, kolor, parzystość, tuzin oraz niskie/wysokie, z animacją zwalniającego koła,
- **blackjack**: 6 talii tasowanych przed każdym rozdaniem, akcje Hit / Stand / Double / Split, wypłata blackjacka 3:2, krupier dobiera do 17, karty rysowane w ASCII, stopniowe odkrywanie kart krupiera,
- walidacja danych wejściowych oraz obsługa błędów za pomocą wyjątków,
- koniec gry, gdy saldo spadnie do zera lub gracz osiagnie sto tysiecy zl

## Zasady gier

**Ruletka:** liczba płaci 36× stawka (łącznie ze zwrotem stawki), kolor, parzystość i niskie/wysokie 2×, tuzin 3×. Zero przegrywa wszystkie zakłady poza zakładem na liczbę 0.

**Blackjack:** wygrana płaci 1:1, blackjack 3:2 (wypłata zaokrąglana w górę do pełnych złotych), remis zwraca stawkę. Double jest możliwy tylko na dwóch kartach, split dla pary kart o równej wartości (jeden split na rozdanie). Krupier dobiera karty do 17.

## Architektura

### Schemat klas

Schemat UML znajduje się w pliku [`docs/uml.png`](docs/uml.png) (źródło: [`docs/uml.puml`](docs/uml.puml)).

![Schemat UML](docs/uml.png)

### Opis klas

| Klasa | Odpowiedzialność |
|---|---|
| `Game` | abstrakcyjna klasa bazowa gier (`play`, `name`, `rules` – metody czysto wirtualne) |
| `Roulette` | ruletka europejska, dziedziczy po `Game` |
| `Blackjack` | blackjack, dziedziczy po `Game`, zawiera obiekt `Deck` |
| `Casino` | menu główne, przechowuje gry (`vector<Game*>`) i gracza |
| `Player` | imię gracza i jego portfel |
| `Wallet` | saldo, wpłaty i wypłaty, kontrola dostępnych środków |
| `Deck` | talia (wiele zestawów kart), tasowanie i dobieranie kart |
| `Hand` | ręka gracza lub krupiera: karty, stawka, wartość, wykrywanie blackjacka i możliwości splitu |
| `Card` | pojedyncza karta (figura i kolor) |
| `Input` | statyczne metody odczytu i walidacji danych od użytkownika |
| `InvalidInputException`, `InsufficientFundsException` | klasy wyjątków |

### Relacje między klasami

- **Dziedziczenie:** `Roulette` i `Blackjack` dziedziczą po `Game`.
- **Kompozycja:** `Player` zawiera `Wallet`, `Blackjack` zawiera `Deck`, `Deck` i `Hand` zawierają `Card`, `Casino` zawiera `Player` oraz jest właścicielem gier (usuwa je w destruktorze).
- **Zależności:** gry korzystają z `Input`, `Wallet` i `Hand`; `Wallet` oraz `Input` rzucają wyjątki.

### Zastosowane mechanizmy programowania obiektowego

- **Enkapsulacja:** pola `private`, dostęp przez gettery i settery (np. `Player::getName`, `Player::setName`, `Wallet::getBalance`).
- **Konstruktory:** domyślne i parametryczne (`Wallet()`, `Wallet(int)`, `Card(int, int)`, `Deck(int)`, `Hand(int)`, `Player(string, int)`).
- **Polimorfizm:** `Casino` przechowuje gry jako `Game*` i wywołuje `name()`, `rules()` oraz `play()` bez znajomości konkretnej klasy pochodnej; metody są oznaczone `virtual` / `override`, destruktor bazowy jest wirtualny.
- **Metody `const`:** wszędzie tam, gdzie nie modyfikują obiektu (`getBalance`, `Hand::value`, `Roulette::isRed` itd.).
- **Przeciążanie operatorów:**
  - `Wallet::operator+=` – dodanie wygranej do salda,
  - `Hand::operator+=` – dodanie karty do ręki,
  - `operator<<` dla `Wallet`, `Card` i `Hand` – wypisywanie obiektów na strumień.
- **Wyjątki:** `Wallet` i `Input` rzucają `InvalidInputException` oraz `InsufficientFundsException`; wyjątki są przechwytywane w pętlach gier i w `Casino::run`, dzięki czemu błędny wybór nie kończy programu.

### Warstwa wizualna

Rysowanie kart i animacja koła ruletki są zrealizowane jako zwykłe funkcje pomocnicze w plikach `Blackjack.cpp` i `Roulette.cpp`. Nie są częścią interfejsów klas, dzięki czemu logika gier jest oddzielona od sposobu wyświetlania.

- **Karty:** każda karta składa się z 5 linii tekstu; ręka jest wypisywana wiersz po wierszu, więc karty stoją obok siebie. Zakryta karta krupiera jest rysowana jako `#####`.
- **Koło ruletki:** pasek z liczbami w kolejności prawdziwego koła europejskiego przesuwa się w lewo, zwalnia i zatrzymuje na wylosowanej liczbie. Wynik jest losowany wcześniej, a animacja jedynie go pokazuje.

## Struktura projektu

```
Casino-cpp/
├── include/        pliki nagłówkowe (.h)
├── src/            implementacje (.cpp) oraz main.cpp
├── docs/           schemat UML
├── .vscode/        konfiguracja budowania w VS Code
└── README.md
```

## Wymagania

- kompilator z obsługą C++17 (np. g++ z MinGW lub GCC),
- terminal obsługujący UTF-8 (symbole kart ♠♥♦♣). Na Windowsie program sam przełącza konsolę na UTF-8 (`SetConsoleOutputCP(CP_UTF8)` w `main.cpp`); zalecany jest Windows Terminal lub terminal wbudowany w VS Code.

Jeśli symbole kart nie wyświetlają się poprawnie, w `Blackjack.cpp` można zmienić tablicę `SUITS` na litery `{"P", "K", "D", "T"}`.

## Kompilacja i uruchomienie

**Linia poleceń (z głównego katalogu projektu):**

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o casino
```

Uruchomienie:

```bash
./casino        # Linux / macOS
.\casino.exe    # Windows (PowerShell)
```

**VS Code:** otwórz folder projektu i uruchom zadanie budowania z pliku `.vscode/tasks.json` (Ctrl+Shift+B).

## Przykład działania

Poniżej fragmenty prawdziwych sesji (wyniki są losowe).

### Menu i ruletka

```
============================ Witaj w Ca$sha Blancka! ============================
Podaj swoje imie: Jan

------------------------------------ MENU ------------------------------------
Jan, saldo: 1000 zł
[1] Ruletka europejska
[2] Blackjack
[0] Wyjscie
> 1

Rodzaj zakladu:
[1] Liczba (0-36)
[2] Kolor
[3] Parzyste / Nieparzyste
[4] Tuzin
[5] Niskie / Wysokie
> 2
[1] Czerwone  [2] Czarne
> 1

Twoje aktualne saldo: 1000 zl
Stawka zakladu (w zł): 100

Kulka sie kreci...

   26     0    32    15   [19]    4    21     2    25

 ======================== wynik zakladu ========================
                    Kulka wpada na: 19 (czerwone)
WYGRANA! Wyplata: 200 zł
```


### Blackjack ze splitem

```
[1] Hit  [2] Stand  [3] Double  [4] Split
> 4
Split! Rozdzielasz pare na dwie rece.
  Reka 2: [K karo] [2 trefl] (wartosc: 12)
>> Reka 1 z 2 (aktywna)
Ty (stawka: 100 zł):
  +-----+ +-----+
  |10   | |A    |
  |  ♠  | |  ♥  |
  |   10| |    A|
  +-----+ +-----+
  Razem: 21

--- Reka 2 z 2 ---
Krupier:
  +-----+ +-----+
  |10   | |#####|
  |  ♦  | |#####|
  |   10| |#####|
  +-----+ +-----+
  Razem: ?
  Reka 1: [10 pik] [A kier] (wartosc: 21)
>> Reka 2 z 2 (aktywna)
Ty (stawka: 100 zł):
  +-----+ +-----+
  |K    | |2    |
  |  ♦  | |  ♣  |
  |    K| |    2|
  +-----+ +-----+
  Razem: 12
[1] Hit  [2] Stand  [3] Double
> 2

-----------------------------------------------------
Krupier odkrywa karte...
Krupier:
  +-----+ +-----+
  |10   | |3    |
  |  ♦  | |  ♣  |
  |   10| |    3|
  +-----+ +-----+
  Razem: 13

Krupier dobiera karte...
Krupier:
  +-----+ +-----+ +-----+
  |10   | |3    | |10   |
  |  ♦  | |  ♣  | |  ♣  |
  |   10| |    3| |   10|
  +-----+ +-----+ +-----+
  Razem: 23  PRZEKROCZYL 21!
-----------------------------------------------------
Reka 1: WYGRANA! Wyplata: 200 zł
Reka 2: WYGRANA! Wyplata: 200 zł
```

### Obsługa błędnych danych

```
[1] Postaw kolejny zaklad
[2] Odejdz od stolu
> abc
Blad: Nieprawidlowa wartosc lub wybor.
```

## Ograniczenia

- Dane wejściowe są czytane ze standardowego wejścia; zamknięcie strumienia (EOF) nie jest obsługiwane.
- Animacje używają `std::this_thread::sleep_for`, więc blokują program na czas ich trwania (ok. 5 sekund przy ruletce).
