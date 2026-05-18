# Linki
- Ankieta: https://docs.google.com/forms/d/1804W6jlNG6yH69tT4J9S0Akqw0yag8lEYpNL3MCyNOA/viewform
- Doc roboczy: https://docs.google.com/document/d/15CTL4p_sGvqkFoF27R9AmvbqK5QMdJYvGSgl-UpRwKE/edit?usp=sharing

# Przygotowanie środowiska do warsztatów

## Wymagania

Przed warsztatami upewnij się, że masz zainstalowane:

- Git
- Visual Studio Code
- Docker
- rozszerzenie **Dev Containers** do Visual Studio Code
- ESP-IDF w wersji **v6.0.1**

# 1. Instalacja Visual Studio Code, Docker i Dev Containers

Skorzystaj z oficjalnej instrukcji Microsoftu:

https://code.visualstudio.com/docs/devcontainers/containers

Przejdź przez sekcję **Getting Started** i wykonaj kroki związane z instalacją:

- Visual Studio Code
- Docker
- rozszerzenia **Dev Containers**

# 2. Weryfikacja działania Dev Containers

## Klonowanie repozytorium

Otwórz terminal i wykonaj:

```sh
git clone https://github.com/anuar2k/warsztaty-debugowanie.git
cd warsztaty-debugowanie
```

## Otwarcie repozytorium w VSCode

Uruchom Visual Studio Code w katalogu repozytorium:

```sh
code .
```

lub otwórz repozytorium ręcznie z poziomu VSCode.

## Uruchomienie Dev Containera

Po otwarciu projektu:

1. W lewym dolnym rogu VSCode kliknij ikonę z dwoma strzałkami (`><`)
2. Wybierz opcję:

```text
Reopen in Container
```

VSCode powinien:
- pobrać wymagany obraz Dockera
- skonfigurować środowisko
- ponownie otworzyć projekt wewnątrz kontenera

Pierwsze uruchomienie może potrwać kilka minut.

## Test działania GCC i GDB

Po otwarciu projektu w Dev Container:

1. Otwórz terminal w VSCode (Ctrl + \`)
2. Wykonaj:

```sh
gcc -g test.c
```

Następnie uruchom debugger:

```sh
gdb ./a.out
```

W konsoli GDB wykonaj kolejno:

```gdb
b main
r
```

Program powinien zatrzymać się na początku funkcji `main`, np.:

```text
Breakpoint 1, main () at test.c:4
4           printf("Test!\n");
```

Aby wyjść z GDB:

```gdb
q
```

następnie potwierdź:

```text
y
```

Jeżeli wszystko działa poprawnie — środowisko desktopowe jest gotowe.

---

# 3. Instalacja ESP-IDF

Zainstaluj ESP-IDF w wersji **stable (v6.0.1)**.

Możesz wybrać:
- instalator GUI
- instalację z linii poleceń

według własnych preferencji.

## Instrukcje instalacji

### Windows

https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/windows-setup.html

### Linux

https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/linux-setup.html

### macOS

https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/macos-setup.html

# 4. Weryfikacja działania ESP-IDF

## Instrukcje

### Windows

https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/windows-start-project.html

### Linux / macOS

https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/linux-macos-start-project.html

W powyższych instrukcjach przejdź kroki aż do sekcji:

```text
Build the Project
```

włącznie.

Nie jest wymagane posiadanie sprzętu przed warsztatami — na tym etapie wystarczy poprawne zbudowanie przykładowego projektu.

## Weryfikacja OpenOCD

Po zakończeniu konfiguracji ESP-IDF, w tym samym terminalu wykonaj:

```sh
openocd --version
```

Wynik powinien przypominać:

```text
Open On-Chip Debugger v0.12.0-esp32-20260304 (2026-03-04-20:06)
Licensed under GNU GPL v2
For bug reports, read
	http://openocd.org/doc/doxygen/bugs.html
```

Jeżeli polecenie działa poprawnie — środowisko ESP-IDF jest gotowe do warsztatów.

# Uwagi

- Nie jest wymagane posiadanie płytki ESP32 przed warsztatami
- W przypadku problemów warto upewnić się, że:
  - Docker jest uruchomiony
  - VSCode poprawnie otworzył projekt w Dev Container
  - korzystasz z terminala skonfigurowanego przez ESP-IDF

