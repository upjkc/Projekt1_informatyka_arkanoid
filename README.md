# Projekt_1_informatyka_sfml_Arkanoid

## Opis
Gra Arkanoid napisana w języku C++ z wykorzystaniem biblioteki SFML. Celem gry jest zniszczenie
wszystkich bloczków/kamieni znajdujących się na planszy za pomocą odbijania piłki od paletki

## Instrukcja uruchomienia
1. Otwórz projekt w Visual Studio
2. Pobrać, skompilować i uruchomić program (pamiętając o zastosowanej bibliotece SFML)
3. Aby rozpocząć nową grę należy wybrać opcje "Nowa gra" w menu głównym

## Działanie gry
- Cel -> zniszczyć wszystkie bloki na planszy
- Bloki mają różne ilości zdrowia (zielone - 1, źółte - 2, czerwone - 3)
- Po nie trafieniu piłką w paletkę pojawia się komunikat "Przegrana"
- Podczas gry można użyć przycisku F5 żeby zapisać stan rozgrywki (zapis w pliku zapis.txt)
- Aby wrócić do zapisanej rozgrywki trzeba wybrać opcje "Wczytaj gre" w menu głównym
- Jeżeli uda ci się zbić wszystkie bloki pojawi się napis "Wygrana"
- Żeby zakończyć rozgrywkę i opuścić program należy wybrać w menu głównym "Wyjście"
- W dowolnym momencie podczas gdy można użyć przycisku ESC żeby wrócić do menu głównego

## Sterowanie
| Przycisk | Działanie |
| --- | --- |
| `↑ / ↓` | wybór opcji w menu głównym |
| `← / → albo A / D` | przemieszczanie się paletką po polu gry |
| `ENTER` | Zatwierdzenie wyboru w menu głównym |
| `ESC` | Powrót do menu głównego |
| `F5` | Zapis aktualnego postępu gry |

## Funkcjonalności
- Działające menu główne
- Zapis/wczytanie postepu gry
- Animacja poruszania sie paletki, pilki
- Mechanizm kolizji
- Obsluga zakonczenia programu
- Sterowanie z klawiatury ruchem paletki
- Bloki o różnych kolorach i punktach życia
- Generowanie planszy z blokami
- Obsługa przegranej, wygranej, powrotu do menu
- Wykorzystanie klas, struktur danych

