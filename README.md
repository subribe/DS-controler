# DS-controler – pierwszy pre-alpha

**Uwaga: pierwsze wydanie eksperymentalne, bez testów na fizycznym ESP32 i w instalacji grzewczej.** Kompilacja firmware zakończona poprawnie. Testy sprzętowe dopiero przed nami; nie używać do sterowania funkcjami bezpieczeństwa kotła.

## Zawartość
- Firmware ESP32-C3 SuperMini, zachowany numer źródłowy `1.0.0-rc1` (status publikacji: **pre-alpha**).
- Kod źródłowy dla Arduino IDE, gotowe obrazy BIN, [instrukcja uruchomienia](START.md), [opis funkcji oraz testów](OBSLUGA.md).
- [Obudowa V2.5 – 3MF](obudowa/DS-controler-V2.5.3mf); do weryfikacji próbnie na drukarce.

## Przeznaczenie
Moduł monitorowania instalacji grzewczej i temperatur pomieszczeń przy pomocy DS18B20. Przykładowe punkty: zasilanie, powrót i bojler. ESP32-C3 SuperMini, komunikacja 1-Wire i Wi-Fi, polski panel WWW, MQTT Discovery do HA, HTTP API/JSON, identyfikacja i wymiana sond, kalibracja, diagnostyka CRC. Limit programowy wynosi 25 lub 50 sond łącznie; nie jest to gwarancja niezawodnej obsługi tylu fizycznych czujników. Wersja ma również opcjonalne GPIO/ADC i wyjścia, domyślnie wyłączone. Docelowo integracja z CELSYNIQ AI i przekazywanie danych do HA.

## Bezpieczeństwo
Testuj na stole, przy niskim napięciu, nie podłączaj do sieci 230 V. Nie używaj jako jedynego sterownika pompy ani zabezpieczenia kotła. Panel i API dostępne wyłącznie w zaufanej sieci lokalnej. Szczegóły okablowania i konfiguracji Arduino IDE w START.md.

## Autor
subribe – pomysł, założenia techniczne i projekt. Kod opracowany z wykorzystaniem AI. Projekt przeznaczony do nieodpłatnego udostępnienia.

Firmware: [GPL-3.0-or-later](LICENSE), zależności pozostają na własnych licencjach. Obudowa: [CC BY-SA 4.0](obudowa/LICENSE-CAD.txt).
