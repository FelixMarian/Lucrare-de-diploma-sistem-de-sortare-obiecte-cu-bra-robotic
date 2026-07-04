# Sistem automat de sortare a cutiilor în funcție de culoare

## Descriere generală

Acest repository conține codul sursă și toate fișierele necesare pentru proiectul de licență intitulat **Sistem automat de sortare a cutiilor în funcție de culoare**.

Proiectul urmărește realizarea unui sistem automatizat capabil să detecteze cutii pe o bandă transportoare, să identifice culoarea acestora și să le sorteze în funcție de culoarea detectată. Sistemul este controlat cu ajutorul unui microcontroler **ESP32**, iar interacțiunea cu utilizatorul se face printr-o aplicație mobilă Android.

Sistemul integrează componente hardware, software embedded și o aplicație mobilă, oferind următoarele funcționalități principale:

* detecția cutiilor ajunse în zona de detecție;
* citirea culorii cutiilor cu senzori TCS3200;
* configurarea culorilor de referință;
* sortarea cutiilor în funcție de culoare;
* controlul benzilor transportoare;
* controlul brațului de sortare prin servomotoare;
* comunicarea prin Wi-Fi între ESP32 și aplicația mobilă;
* pornirea și oprirea sistemului din aplicația mobilă;
* afișarea statisticilor de sortare.

În cadrul repository-ului sunt incluse atât codul sursă, cât și fișierele 3D necesare pentru realizarea componentelor mecanice ale sistemului.

## Repository

Codul sursă complet al proiectului este disponibil la următoarea adresă:

**Repository Git:** ```text
https://github.com/FelixMarian/Lucrare-de-diploma-sistem-de-sortare-obiecte-cu-bra-robotic
```

## Structura livrabilelor

Repository-ul este organizat în mai multe componente principale:

```text
Proiect/
│
├── ESP32/
│   ├── main.cpp
│   ├── PCA/
│   ├── Relay/
│   ├── TCS3200/
│   ├── Wenglor/
│   ├── WiFiModule/
│   ├── NeoPixel/
│   └── Tst/
│
├── MobileApp/
│   └── codul sursă al aplicației Android
│
├── 3D/
│   └── modele 3D utilizate pentru realizarea componentelor mecanice
│
├── Documentatie/
│   └── fișiere aferente documentației proiectului
│
└── README.md
```

## Montajul schemei electronice

Înainte de încărcarea și rularea aplicației pe microcontrolerul ESP32, trebuie realizat montajul schemei electronice a sistemului. Schema electronică este disponibilă în folderul `Documentatie` și trebuie consultată pentru conectarea corectă a tuturor componentelor hardware.

Montajul presupune conectarea microcontrolerului ESP32 cu senzorii de culoare TCS3200, senzorul Wenglor, modulul PCA9685, servomotoarele, releele pentru benzile transportoare și banda LED RGB NeoPixel. De asemenea, trebuie respectate tensiunile de alimentare specifice fiecărei componente și trebuie verificată izolarea conexiunilor electrice înainte de alimentarea sistemului.

După finalizarea montajului, se recomandă testarea individuală a componentelor în modul `DEVEL`, pentru verificarea funcționării corecte a senzorilor, releelor, servomotoarelor și benzii LED.

## Componenta ESP32

Codul pentru microcontrolerul ESP32 este realizat în C/C++ și este organizat modular. Fiecare componentă hardware importantă are un modul software dedicat.

Modulele principale sunt:

* `main.cpp` – conține logica principală de funcționare a sistemului;
* `PCA` – controlează servomotoarele prin modulul PCA9685;
* `Relay` – controlează releele pentru benzile transportoare;
* `TCS3200` – gestionează senzorii de culoare;
* `Wenglor` – citește senzorul de detecție a cutiei;
* `WiFiModule` – gestionează conexiunea Wi-Fi și serverul web local;
* `NeoPixel` – controlează banda LED RGB utilizată pentru diagnoză;
* `Tst` – conține funcțiile utilizate în modul de dezvoltare și testare.

## Componenta aplicației mobile

Aplicația mobilă este realizată în **Kotlin**, folosind **Jetpack Compose** pentru interfața grafică.

Aplicația permite:

* introducerea și salvarea adresei IP a microcontrolerului ESP32;
* verificarea conexiunii cu sistemul prin mesaje de tip heartbeat;
* configurarea celor trei culori utilizate pentru sortare;
* pornirea sistemului;
* oprirea sistemului;
* afișarea statisticilor de sortare;
* afișarea stării conexiunii cu ESP32.

Comunicarea dintre aplicația mobilă și ESP32 se realizează prin cereri HTTP trimise către serverul web local pornit pe microcontroler.

## Cerințe software

Pentru compilarea și rularea proiectului sunt necesare următoarele aplicații:

### Pentru ESP32

* Visual Studio Code;
* extensia PlatformIO;
* platforma pentru ESP32 instalată în PlatformIO;
* cablu USB pentru încărcarea programului pe ESP32.

### Pentru aplicația mobilă

* Android Studio;
* Android SDK instalat;
* telefon Android sau emulator;
* conexiune Wi-Fi comună între telefon și ESP32.

## Pași de compilare pentru ESP32

1. Se deschide proiectul ESP32 în Visual Studio Code.
2. Se verifică existența extensiei PlatformIO.
3. Se verifică fișierul de configurare al proiectului, în care trebuie să fie selectată placa ESP32 utilizată.
4. Se conectează microcontrolerul ESP32 la calculator prin USB.
5. Se compilează proiectul folosind opțiunea:

```text
PlatformIO: Build
```

6. Dacă proiectul se compilează fără erori, codul se încarcă pe ESP32 folosind opțiunea:

```text
PlatformIO: Upload
```

7. Pentru monitorizarea mesajelor transmise de ESP32, se poate deschide monitorul serial:

```text
PlatformIO: Serial Monitor
```

## Pași de configurare pentru ESP32

Înainte de rularea sistemului, trebuie configurate datele rețelei Wi-Fi în codul sursă, în modulul responsabil de comunicație.

Se vor verifica următoarele valori:

```cpp
ssid = "NUME_RETEA_WIFI";
password = "PAROLA_RETEA_WIFI";
```

După conectarea la rețeaua Wi-Fi, ESP32 afișează în monitorul serial adresa IP locală. Această adresă trebuie introdusă în aplicația mobilă pentru ca telefonul să poată comunica cu microcontrolerul.

## Pași de compilare pentru aplicația mobilă

1. Se deschide proiectul aplicației mobile în Android Studio.
2. Se așteaptă sincronizarea proiectului Gradle.
3. Se conectează un telefon Android la calculator sau se pornește un emulator.
4. Se selectează dispozitivul pe care va rula aplicația.
5. Se apasă butonul:

```text
Run
```

6. Android Studio compilează aplicația și o instalează pe dispozitivul selectat.

## Pași de instalare a aplicației mobile

Aplicația poate fi instalată în două moduri:

### Instalare directă din Android Studio

1. Se conectează telefonul Android la calculator.
2. Se activează modul Developer Options și USB Debugging pe telefon.
3. Se rulează aplicația din Android Studio.
4. Aplicația este instalată automat pe telefon.

### Instalare prin fișier APK

1. Se generează fișierul APK din Android Studio.
2. Fișierul APK este copiat pe telefon.
3. Se permite instalarea aplicațiilor din surse externe.
4. Se instalează aplicația prin deschiderea fișierului APK.

## Pași de lansare și utilizare a aplicației

1. Se realizează montajul schemei electronice conform schemei disponibile în documentație.
2. Se verifică alimentarea componentelor și conexiunile electrice.
3. Se alimentează sistemul hardware.
4. Se pornește microcontrolerul ESP32.
5. Se verifică în monitorul serial adresa IP primită de ESP32.
6. Se deschide aplicația mobilă.
7. Dacă adresa IP afișată în aplicație nu corespunde cu cea a ESP32, se apasă butonul `Change IP` și se introduce adresa corectă.
8. După stabilirea conexiunii, aplicația afișează starea `Connected`.
9. Se configurează cele trei culori prin butoanele dedicate:

   * `Configurare Culoare 1`;
   * `Configurare Culoare 2`;
   * `Configurare Culoare 3`.

10. După configurarea culorilor, se pornește sistemul prin butonul `Start`.
11. Sistemul detectează, citește și sortează cutiile automat.
12. Statisticile de sortare sunt afișate în aplicația mobilă.
13. Sistemul poate fi oprit prin butonul `Stop`.

## Moduri de lucru

Proiectul folosește directive de preprocesare pentru alegerea modului de funcționare:

```cpp
#define DEVEL 0
#define DEBUG 0
```

Modurile utilizate sunt:

* **Mod normal** – sistemul rulează fluxul complet de funcționare;
* **Mod DEBUG** – sistemul rulează fluxul complet, dar afișează mesaje suplimentare pentru depanare;
* **Mod DEVEL** – sistemul permite testarea individuală a componentelor prin comenzi transmise în monitorul serial.

## Observații

* Telefonul mobil și ESP32 trebuie să fie conectate la aceeași rețea Wi-Fi.
* Adresa IP a ESP32 poate fi diferită după repornirea sistemului, dacă nu este configurată static.
* În cazul în care aplicația afișează `Not connected`, trebuie verificată conexiunea Wi-Fi și adresa IP introdusă.
* Înainte de alimentarea sistemului, trebuie verificate conexiunile electrice și izolarea firelor.
* Fișierele binare generate la compilare nu trebuie încărcate în repository.

