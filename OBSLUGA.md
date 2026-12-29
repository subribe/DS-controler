# Konfiguracja i próby odbiorcze

## Sondy

Numery są trwałymi miejscami w HA. ROM wskazuje fizyczną sondę. Zmiana nazwy utrzymuje unique_id. HA może pozostawić wcześniejsze entity_id lub własną nazwę użytkownika. Przeniesienie na inny numer zmienia tożsamość encji. Sama zmiana kolejności wykrycia nie zmienia przypisań.

- Jasnoczerwone tło oznacza sondę bez przypisania. Wybierz wolny numer i nazwę z a–z, 0–9 i _. Zapisz osobno każdy wiersz. Notatka montażowa może mieć do 80 bajtów.
- Odłączenie pozostawia miejsce. Po wykryciu braku pomiaru panel pokazuje N/A, JSON zwraca null i HA otrzymuje niedostępność. Wybór N/A z zapisem albo kosz zwalnia numer, usuwa nazwę i notatkę z miejsca oraz czyści konfigurację Discovery. Podłączona sonda zostaje widoczna jako nowa.
- Wymiana bez zmiany numeru w HA wymaga zaznaczenia starego wpisu oraz nowej sondy i użycia Zamień sondy. Nie usuwaj najpierw starego wpisu. Przy dwóch przypisanych sondach zamienią się ich adresy. Numery, nazwy i notatki pozostają na miejscach, korekta podąża za fizyczną sondą.
- Kalibracja jednopunktowa trwa 60 sekund. Użyj wymieszanej kąpieli, zanurz same końcówki. Zaznacz sondy i wybierz termometr odniesienia albo inną sondę. Po pomiarze zastosuj korekty. Zakres ±10 °C, krok 0,1 °C. Brak pełnej serii blokuje zapis.
- Kalibracja dwupunktowa przyjmuje surowe odczyty i odpowiadające im wzorce. Wybierz jedną sondę. Punkty oddal o minimum 5 °C. Krzywa zastępuje wcześniejszą korektę. Wyzerowanie czyści obie korekty. Test magistrali wykonuje 100 cykli. Sprawdź CRC i braki również w Diagnostyce.
- Domyślnie odczyt i publikacja co 5 s. Rozdzielczość DS18B20 12 bitów. Pierwszy odczyt dokładnie 85 °C wymaga potwierdzenia. Rozszerzenie do 50 sond włącza się w Ustawieniach. Przed powrotem do 25 zwolnij numery 26–50. Zachowaj rezerwę na podmianę sondy.

## GPIO i wyjścia

Dostępna pula GPIO 0, 1, 3, 4, 5, 6, 7, 10. Domyślnie GPIO4 zajmuje 1-Wire. Zapisane przydziały wykluczają się. Aby przenieść pin do innej funkcji, najpierw zwolnij go i zapisz. Trzy linie sond używają protokołu 1-Wire. Projekt nie zawiera sterownika I²C. Liczba fizycznych pinów ogranicza łączną liczbę aktywnych funkcji.

- Trzy ADC udostępniają RAW 0–4095 z GPIO0, 1, 3. Nie utożsamiaj 4095 z dokładnym napięciem 3,3 V. Skalowanie po stronie HA. Stosuj odpowiedni układ dopasowania napięć, bez sygnałów ujemnych lub powyżej napięcia zasilania GPIO.
- Trzy wejścia cyfrowe z podciąganiem obsługują styk do masy, filtr drgań albo licznik zboczy. Przy nagłym zaniku zasilania może zginąć ostatnia minuta naliczeń.
- Trzy przekaźniki domyślnie wyłączone. Aktywacja wymaga hasła, wolnego GPIO, nazwy i ustawienia polaryzacji. Zapis kanału powoduje restart. Wyłączone kanały są pomijane w HA i API. Włączone obsługuje panel, HA lub autoryzowane API. Brak zależności od temperatury.
- Na początek ustaw start OFF, awarię MQTT OFF i impuls 0. Opcja odtworzenia korzysta z ostatniego okresowego zapisu. Impuls jest programowy i może ulec wydłużeniu np. przy zablokowanym HTTP. Reakcja na brak MQTT jest jednorazowa po zadanym czasie i wymaga skonfigurowanego brokera. Nie jest blokadą niezależną od programu.

**Testuj tylko niskonapięciowo.** Użyj wejścia sterownika zgodnego z 3,3 V oraz sprzętowego wymuszenia stanu nieaktywnego podczas bootowania. GPIO nie zasila cewki. Sprawdź zachowanie przy braku zasilania, resecie, programowaniu i zaniku Wi-Fi. Moduł nie pełni funkcji bezpieczeństwa kotła. Nie powierzaj mu ochrony przed przegrzaniem lub jedynego sterowania pompą. Nie podłączaj napięcia sieciowego do płytki.

## MQTT i HA

Domyślna baza to ds_ i 12 małych znaków szesnastkowych MAC bez separatorów. Zmiana prefiksu dotyczy tematów danych. Używaj unikalnej bazy dla każdego modułu.

| Temat względem bazy | Zawartość |
|---|---|
| status | online lub offline, Last Will |
| state | sonda_01 … sonda_50 dla przypisanych miejsc, ip, rssi, uptime, disconnects, active |
| io | relay_1, adc_1, input_1 lub counter_1 itd. |
| set/0 … set/2 | ON lub OFF dla przekaźników 1–3 |
| set/3 | ON uruchamia moduł ponownie |

Polecenia publikuj bez retain. Moduł ignoruje komunikaty odtworzone z retain przy subskrypcji. Dostępu MQTT pilnuje broker, a nie hasło HTTP. Ogranicz ACL wysyłania poleceń do uprawnionych klientów. Moduł musi móc publikować własne dane i konfiguracje homeassistant/+/…/config oraz czytać homeassistant/status i własne set/+. Po zamianie brokera stare wpisy można posprzątać automatycznie tylko przy dostępie do poprzedniego brokera. Encje ze starszego firmware o innych identyfikatorach mogą wymagać osobnego usunięcia. TLS wymaga NTP, poprawnej nazwy serwera i CA PEM do 3072 bajtów. Przy wymianie serwera wpisz hasło ponownie.

## HTTP i Python

Domyślnie odczyt publiczny w LAN, zapis API wyłączony. Adresy GET można wyłączyć razem. GET /api/temperatures zwraca sensors i io. GET /api/diagnostics zwraca uptime, rssi, mqtt, disconnects, freeHeap, cycle, bus i io. Kody linii 0 wyłączona, 1 wykryto urządzenia, 2 pusta, 3 stan niski. Przykład bez dodatkowych bibliotek w pliku odczyt.py.

Sterowanie wymaga ustawionego hasła administratora oraz osobnego tokenu Bearer 24–64 znaki i aktywacji sterowania API. Zmiana hasła kasuje token. Przykład dla przekaźnika 1, polecenie wyłączenia, tylko do prób na stole.

```sh
curl -X POST http://ds-controler.local/api/relay -H "Authorization: Bearer TWOJ_TOKEN" -d "number=1&state=0"
```

HTTP 403 oznacza m.in. wyłączone sterowanie lub zły token. 409 oznacza niedostępny kanał lub błędne parametry. Przy braku mDNS podstaw IP modułu.

## Kontrola na płytce przed montażem

1. Sprawdź hotspot, błędne hasło Wi-Fi, poprawny zapis i połączenie po odcięciu zasilania. Zweryfikuj WDT w diagnostyce.
2. Przypisz jedną sondę, uruchom test 100 cykli. Odłącz sondę przy wyłączonym zasilaniu. Sprawdź po restarcie brak temperatury pod właściwym numerem. Podłącz ponownie i sprawdź powrót.
3. Dodaj kolejne sondy. Powtórz test na docelowych przewodach, również podczas pracy pomp. Sprawdź zgodność panelu, API i HA oraz reakcję na zanik Wi-Fi i brokera.
4. Zweryfikuj zmianę nazwy, zamianę miejsc, zwolnienie numeru i automatyczne sprzątanie encji na używanym brokerze.
5. Przekaźniki sprawdź miernikiem lub kontrolką bez obciążeń. Przetestuj polaryzację, restart, opóźnienie startu, utratę MQTT i odmowę sterowania przy złym tokenie.
6. Sprawdź BOOT przez 10 s, ponowne połączenie i zachowanie przypisań. Ustaw ponownie hasło przed testem wyjść.
