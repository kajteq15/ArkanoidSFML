# Arkanoid (C++ / SFML 2)

Klasyczny Arkanoid napisany w C++ z użyciem biblioteki SFML 2.6.2. Projekt powstawał etapami na zajęcia z programowania — zamiast wrzucać wszystko do jednego pliku, rozbiłem całość na osobne klasy, dodałem proste menu, zapisywanie gry do pliku i tablicę najlepszych wyników.

## Jak to wygląda i co działa

Gra odpala się w oknie 800×600 (60 FPS). Najpierw wita Cię menu główne (`Nowa gra`, `Wczytaj gre`, `Wyniki`, `Wyjscie`), po którym chodzisz strzałkami — aktualnie zaznaczona opcja świeci się na jaskrawy zielony.

W samej rozgrywce masz czerwoną paletkę na dole, białą piłkę i planszę 7×6 z kolorowymi klockami o różnej wytrzymałości:
- górne 2 rzędy (jasnoniebieskie) — 3 trafienia,
- środkowe 2 rzędy (różowo-fioletowe) — 2 trafienia,
- dolne 3 rzędy (pomarańczowe) — 1 trafienie.

Po każdym trafieniu klocek zmienia kolor, a jak zejdzie do zera, znika i jest usuwany z wektora. Piłka rozpoznaje, czy trafiła w klocek z boku, czy od góry/dołu, więc odbija się w dobrą stronę. Za każde trafienie leci `+10 pkt` (aktualny wynik widać na pasku tytułu okna). Po wygranej albo przegranej wynik powyżej zera zapisuje się automatycznie do `wyniki.txt`, gdzie trzymane jest top 5 posortowane od najwyższego.

W konsoli w tle lecą też co 5 klatek współrzędne i prędkość piłki oraz komunikaty o odbiciu od paletki, wygranej albo przegranej.

## Sterowanie

- **Menu:** strzałki `↑` / `↓` do wyboru, `Enter` żeby zatwierdzić.
- **W grze:** `A` / `D` albo strzałki `←` / `→` (ruch paletki), `F5` (zapis gry do `zapis.txt`), `ESC` (powrót do menu).
- **Ekran wyników:** `ESC` albo `Enter`, żeby wrócić.

## Jak podzielony jest kod

- `main.cpp` — tworzy okno, pilnuje pętli zdarzeń i przełącza między stanami (`Menu`, `Playing`, `Scores`, `Exiting`).
- `Game.h` / `Game.cpp` — cała logika rozgrywki: układanie bloków, ruch, kolizje, usuwanie zbitych klocków, punkty i rysowanie. Tutaj też siedzą kolory bloków (`Stone::m_colorLUT`).
- `GameState.h` / `GameState.cpp` — zapisuje i wczytuje stan planszy do pliku `zapis.txt` (pozycja paletki, pozycja i prędkość piłki oraz wszystkie żywe klocki z ich HP).
- `Menu.h` — obsługa menu, ładowanie czcionki (`arial.ttf` albo zapasowo systemowy Arial z Windowsa) oraz zapis/wyświetlanie top 5 wyników z `wyniki.txt`.
- `Paletka.h`, `Pilka.h`, `Stone.h` — osobne klasy dla obiektów na planszy. `Stone` dziedziczy po `sf::RectangleShape`, żeby nie pisać od nowa rysowania i pozycji.

### Format plików z zapisem

Jeśli chcesz podejrzeć albo ręcznie sprawdzić pliki tworzone przez grę:

`zapis.txt`:
```text
PADDLE <x> <y>
BALL <x> <y> <vx> <vy>
BLOCKS_COUNT <ile>
<x> <y> <hp>
...
```

`wyniki.txt` — po prostu lista liczb, jedna w linii (maksymalnie 5 najlepszych).

## Jak to uruchomić u siebie

Kod jest pisany pod **SFML 2.x** (nie zadziała bez przeróbek na nowszym SFML 3) i sprawdzany na Windowsie w Visual Studio (2022 / 2026) z pakietem *Desktop development with C++*.

1. Pobierz **SFML 2.6.2 (Visual C++ 17 (2022) - 64-bit)** i rozpakuj np. do `C:\SFML`.
2. Otwórz `Arkanoid.sln` w Visual Studio i ustaw na górze `Debug` oraz `x64`.
3. W **Projekt → Właściwości**:
   - **C/C++ → Ogólne → Dodatkowe katalogi plików nagłówkowych:** `C:\SFML\include`
   - **Konsolidator → Ogólne → Dodatkowe katalogi bibliotek:** `C:\SFML\lib`
   - **Konsolidator → Dane wejściowe → Dodatkowe zależności:**
     - dla `Debug`: `sfml-graphics-d.lib;sfml-window-d.lib;sfml-system-d.lib;`
     - dla `Release`: `sfml-graphics.lib;sfml-window.lib;sfml-system.lib;`
4. Zbuduj projekt (`Ctrl + Shift + B`), a potem skopiuj z `C:\SFML\bin` trzy pliki DLL (`sfml-graphics-d-2.dll`, `sfml-window-d-2.dll`, `sfml-system-d-2.dll` — albo wersje bez `-d-` dla Release) bezpośrednio do folderu z wygenerowanym `Arkanoid.exe`, czyli np. `x64\Debug\`. Bez tego wyskoczy błąd o brakujących bibliotekach.
5. Odpal przez `Ctrl + F5`.

## Jedna rzecz do poprawki w przyszłości

Zapis pod `F5` pamięta sam układ planszy, pozycję paletki i piłki, ale nie zapisuje jeszcze aktualnie zdobytych punktów z przerwanej gry.