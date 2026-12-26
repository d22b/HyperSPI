# Heimkino · HyperSPI V11 für 198 SK6812 RGBW Cold White

Raspberry Pi 4 mit HyperHDR 22, SPI0 CE0 und LOLIN S2 Mini (ESP32-S2FNR2).
Die Belegung stammt aus dem [letzten eigenen Stand](https://github.com/d22b/HyperSPI/tree/2c179fda838b265563e54e46df2efff95bea7bb2).
Die Kabelfarben sind aus den Fotos vom 26.12.2026 abgeleitet. Vor dem Einschalten die Enden der vier abgezogenen Leitungen mit dem Durchgangsprüfer zuordnen. Pi, LED-Netzteil und USB dazu abziehen.

## Vier Leitungen vom Pi zum S2

| Farbe laut Foto | Signal | Pi, physischer Pin | Pi, BCM | S2 Mini |
|---|---|---:|---|---|
| Violett | MOSI | **19** | GPIO 10 | GPIO 13 |
| Grau | SCLK | **23** | GPIO 11 | GPIO 10 |
| Weiß | CE0 | **24** | GPIO 8 | GPIO 8 |
| Blau | Masse | **20** oder 25 | GND | GND |

**Pi wie im Foto** mit USB und Ethernet rechts, GPIO-Leiste oben. Von links ab 1 zählen. Die obere Reihe liegt am Platinenrand. Jede Spalte der Tabelle ist ein Pinpaar.

| Reihe | 9 | 10 | 11 | 12 | 13 |
|---|---|---|---|---|---|
| Außen | 18 frei | 20 Blau | 22 frei | 24 Weiß | 26 frei |
| Innen | 17 frei | 19 Violett | 21 frei | 23 Grau | 25 alternativ GND |

Im Foto scheint Violett auf 21 (MISO) zu sitzen. Das ist eine Position zu weit rechts. Zwischen Violett und Grau bleibt ein Platz frei. Das blaue Ende am Pi ist verdeckt. Pin 22 ist kein Massepin. Für diese vier Verbindungen wird keine Versorgungsspannung vom Pi benötigt.

**S2 wie im Foto** mit Antenne oben und USB-C unten. Links innen von oben die Plätze 5, 6 und 7 für Weiß, Grau und Violett. Rechts Blau an GND. Die Beschriftung und die Durchgangsmessung haben Vorrang. GPIO 34 ist nur der unbeschaltete MISO-Parameter der SPI-Bibliothek.

## LED-Ausgänge

| S2 | Anzahl | Reihenfolge ab Dateneingang, ab 1 gezählt |
|---|---:|---|
| GPIO 16 | 87 | 1 bis 87 |
| GPIO 7 | 111 | 198 rückwärts bis 88 |

Die Ausgänge folgen der alten Build-Konfiguration. Der Verlauf bis zum Streifen ist auf den Fotos nicht sichtbar. In HyperHDR weiter **eine** Kette mit 198 LEDs einstellen. HyperSPI auf `/dev/spidev0.0`, ESP32, 25 MHz wie bisher. Die zweite Umkehrung in der Software vermeiden.

## Firmware bauen und aktualisieren

Basis [awawa-dev v11.0.0](https://github.com/awawa-dev/HyperSPI/tree/497ccf1102b196bf6a7dbf40a3584b892b896ab3). Abweichungen stehen in [platformio.ini](platformio.ini) und [src/main.cpp](src/main.cpp). Bei späteren Updates beide Dateien prüfen. Standardimages verwenden GPIO 7 für den Takt und kollidieren hier mit dem zweiten LED-Ausgang.

Mit PlatformIO im Projektverzeichnis ausführen.

```sh
pio run -e s2_mini_SK6812_RGBW_COLD
```

Die Anwendungsdatei liegt unter `.pio/build/s2_mini_SK6812_RGBW_COLD/`. Nur die Datei mit dem Zusatz `_d22b_87_111.bin` verwenden. Zum Update den S2 von der Anlage trennen und per USB am PC anschließen. Taste 0 halten, RST drücken und loslassen, dann 0 loslassen. Den aktuellen Bootloader-Port prüfen. Im Ordner mit der BIN unter PowerShell mit Python und esptool 5 ausführen. COM8 gegebenenfalls ersetzen.

```powershell
python -m serial.tools.list_ports -v
python -m esptool --chip esp32s2 --port COM8 --before no-reset write-flash 0x10000 hyperspi_esp32_s2_mini_SK6812_RGBW_COLD_d22b_87_111.bin
```

Kein vollständiges Löschen. Keine Factory-Datei an diese Adresse schreiben. Erst nach erfolgreicher Verifikation USB abziehen und stromlos verkabeln. Vor dem Einbau mit geringer Helligkeit Rot, Grün, Blau und Weiß testen. Einen einzelnen Lichtpunkt über 87/88 und 198/1 bewegen und auf Sprünge achten.

[Pi SPI0](https://pinout.xyz/pinout/spi) · [S2 Mini](https://www.wemos.cc/en/latest/s2/s2_mini.html)

## Test bei Änderungen

Unter Linux im Projektverzeichnis `sh checks/run.sh` mit einem C++14-Compiler starten. Der Test prüft die SPI-Konfigurationszeile und führt die Segmentzuordnung aus `include/base.h` mit simulierten LED-Ausgängen für alle 198 Positionen aus. Die elektrische Verbindung muss separat am Gerät geprüft werden.

## Geprüfte Anwendungsdatei für V11.0.0

[Download](https://raw.githubusercontent.com/d22b/HyperSPI/master/firmware/v11.0.0/hyperspi_esp32_s2_mini_SK6812_RGBW_COLD_d22b_87_111.bin) · [Quellstand](https://github.com/d22b/HyperSPI/tree/de62d20ff6137c5a383eba7fc28f88d3775f9a9a) · [SHA-256](firmware/v11.0.0/SHA256SUMS)

277568 Bytes, Anwendung ab 0x10000. Build mit espressif32 6.0.0 und lokal eingebundenen Git-Checkouts von NeoPixelBus cb98c52 und ESP32DMASPI 0.2.0 (9a77471). Segmenttest und ESP-Imageprüfung bestanden. Die Prüfung am Gerät steht aus.

PowerShell im Downloadordner, wenn Python wie bisher über die Variable `$python` aufgerufen wird. Nur bei angezeigtem Bootloader COM8 verwenden.

```powershell
$f = 'hyperspi_esp32_s2_mini_SK6812_RGBW_COLD_d22b_87_111.bin'
if ((Get-FileHash $f -Algorithm SHA256 -ErrorAction Stop).Hash -ne 'b74a3a3c72715b276f056ca893b9adb9225508ab65e0034a404ca118690c74c3') {
    throw 'Falsche Datei oder Prüfsumme'
}
& $python -m esptool --chip esp32s2 --port COM8 --before no-reset write-flash 0x10000 $f
```
