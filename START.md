# DS-controler · ESP32-C3 SuperMini · 1.0.0-rc1

Projekt do Arduino IDE z panelem po polsku i MQTT Discovery dla Home Assistanta. Kompilacja zakończona poprawnie. Wersja do prób na stole. Brak testu na fizycznym egzemplarzu. Pierwsze uruchomienie wykonaj z jedną sondą, bez podłączonych przekaźników.

## Podłączenie

Odłącz zasilanie na czas lutowania. Sprawdź oznaczenia swojej wersji płytki i wyprowadzenia sondy. Kolory przewodów bywają różne.

| ESP32-C3 SuperMini | Połączenie |
|---|---|
| USB-C | 5 V, zasilacz izolowany lub USB komputera do programowania |
| 3V3 | VDD sondy DS18B20 i jeden koniec rezystora 4,7 kΩ |
| GPIO4 | DQ sondy i drugi koniec rezystora 4,7 kΩ |
| GND | Masa sond |
| GPIO9 | Wbudowany BOOT, aktywny LOW |
| GPIO8 | Wbudowana dioda, założono aktywną LOW |

Wszystkie sondy na jednej linii łącz równolegle. Jeden rezystor podciągający na linię, nawet przy wielu sondach. Używaj zasilania trzyprzewodowego. Dwie kolejne linie 1-Wire możesz uruchomić w Ustawieniach. Każda wymaga własnego podciągania do 3,3 V. Unikaj długich odgałęzień. Limit programowy wynosi 25 lub 50 łącznie. Nie jest to gwarancja wydajności zasilania ani transmisji. Nawet przy kablach do 3 m sprawdź przebiegi, napięcie i błędy CRC przy jednoczesnej konwersji. Dodatkowe stabilizowane zasilanie sond wymaga wspólnej masy. Nie łącz równolegle wyjść stabilizatorów. Nie podawaj 5 V na GPIO.

## Wgranie przez Arduino IDE 2

1. Rozpakuj cały ZIP. Zachowaj katalog DS_controler wraz z plikami .h. Otwórz **DS_controler/DS_controler.ino**.
2. W preferencjach, w dodatkowych adresach URL menedżera płytek, dodaj poniższy adres.

   https://espressif.github.io/arduino-esp32/package_esp32_index.json

3. W menedżerze płytek zainstaluj **esp32 by Espressif Systems 3.3.7**. W menedżerze bibliotek wybierz **OneWire 2.3.8** (Paul Stoffregen i współautorzy) oraz **ArduinoJson 6.21.5** (Benoit Blanchon). MQTT i pozostałe zależności zawiera pakiet ESP32.
4. Ustaw profil jak w tabeli. Podłącz płytkę przewodem USB-C z transmisją danych i wybierz port.
5. Kliknij Wgraj. Przy braku portu przytrzymaj BOOT, naciśnij i zwolnij RESET, puść BOOT. Wybierz ponownie port. Po zaprogramowaniu w razie potrzeby krótko naciśnij RESET.

| Narzędzia | Wartość |
|---|---|
| Board | ESP32C3 Dev Module |
| USB CDC On Boot | Enabled |
| CPU Frequency | 160 MHz |
| Flash Size | 4 MB, sprawdź na swoim egzemplarzu |
| Flash Mode / Frequency | DIO / 80 MHz |
| Partition Scheme | Huge APP (3MB No OTA/1MB SPIFFS) |
| Upload Speed | 460800, przy problemach 115200 |
| Erase All Flash Before Sketch Upload | Disabled przy aktualizacji |

Na nowym module z nieznaną zawartością możesz przy pierwszej instalacji wybrać Enabled, jeżeli zgadzasz się na usunięcie całej pamięci. Przy kolejnych wgraniach wróć do Disabled. Panel jest wkompilowany. LittleFS zajmuje partycję oznaczoną spiffs, formatuje się automatycznie tylko gdy jest pusta. Komunikat o błędzie pamięci na używanej płytce może oznaczać inny format partycji. Pełne kasowanie usuwa również dotychczasowe ustawienia.

## Alternatywa z gotowym obrazem

W katalogu firmware jest **DS_controler.ino.merged.bin**. To pełny obraz 4 MiB od adresu **0x0** do pierwszej instalacji. Nadpisuje całą pamięć, również ustawienia. Tylko dla ESP32-C3 z 4 MB flash. W terminalu w katalogu firmware z esptool 5.1.0 zastąp COM9 swoim portem. Najpierw potwierdź model i pojemność.

```text
esptool --chip esp32c3 --port COM9 flash-id
esptool --chip esp32c3 --port COM9 write-flash 0x0 DS_controler.ino.merged.bin
esptool --chip esp32c3 --port COM9 verify-flash 0x0 DS_controler.ino.merged.bin
```

Plik DS_controler.ino.bin zawiera wyłącznie aplikację dla identycznego układu partycji pod 0x10000. Nie wgrywaj go od zera. Do aktualizacji najprościej użyć Arduino IDE. Nie ma OTA.

## Uruchomienie

1. Połącz się z otwartym hotspotem **DS-controler**. Pozostań w sieci mimo braku internetu. Otwórz **http://192.168.4.1/**. Tryb konfiguracji udostępnia tylko Wi-Fi. Przeprowadź ten etap w kontrolowanym miejscu.
2. Wpisz SSID sieci 2,4 GHz i hasło. Błąd po około 20 s pozostawia hotspot. Po sukcesie dioda ma błysnąć trzy razy powoli, potem krótko co 5 s. Zapisana sieć jest ponawiana do skutku. Szybkie miganie sygnalizuje próbę połączenia.
3. Wróć do domowej sieci. Otwórz **http://ds-controler.local/** albo IP z listy klientów DHCP routera. Kolejne urządzenia konfiguruj pojedynczo, zmieniając mDNS. Przy zmianie IP zatwierdź nowy adres w ciągu 90 s, w przeciwnym razie moduł wycofa zmianę po restarcie.
4. Ustaw hasło panelu w Ustawieniach. Login **admin**. Jest ono wymagane do włączenia przekaźników. HTTP Basic i token API są przesyłane bez szyfrowania. Ogranicz dostęp do zaufanej sieci. Nie wystawiaj panelu do internetu. Dane dostępowe są przechowywane lokalnie bez szyfrowania flash.
5. Przejdź do Sond. Ogrzej jedną sondę po włączeniu identyfikacji. Wybierz numer, nazwij ją np. zasilanie i kliknij dyskietkę. Powtórz dla powrot i bojler. Odczyty powinny pojawić się automatycznie.
6. W zakładce Połączenie wpisz host Mosquitto, port (zwykle 1883), login i hasło, odznacz wyłączenie MQTT. Zapis wykonuje próbę połączenia. Nieudana próba zachowuje poprzednią konfigurację. Sukces potwierdza sesję z brokerem, nie potwierdza uprawnień do tematów ani odbioru przez HA.
7. W Home Assistant włącz integrację MQTT z tym samym brokerem i automatycznym wykrywaniem pod homeassistant. Szczegóły w OBSLUGA.md.

**Reset połączenia** — przy działającym module przytrzymaj BOOT przez co najmniej 10 s i puść po zmianie migania. Resetuje Wi-Fi, mDNS, statyczny adres, hasło panelu oraz token sterowania API. Zostawia sondy, kalibrację, kanały i konfigurację brokera. Wyjścia pozostają zablokowane do ponownego ustawienia hasła. Po jego ustawieniu ponownie obowiązują zapisane tryby startowe. Nie trzymaj BOOT podczas włączania zasilania, bo wejdziesz do bootloadera. Pełny reset jest osobną operacją w panelu.
