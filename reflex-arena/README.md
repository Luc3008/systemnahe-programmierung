# Reflex Arena - Reaktionszeit-Spiel

UART-basiertes Reaktionsspiel fuer ARM Cortex-M3 (MPS2-AN385 / QEMU).

## Starten

```bash
# Bauen
make clean && make

# Ausfuehren (QEMU)
make run
```

Beenden mit `Ctrl+A`, dann `X` (QEMU-Konsole).

## Tasten

| Taste      | Funktion                         |
|------------|----------------------------------|
| `s`/ENTER  | Runde starten                    |
| `h`        | Hilfe anzeigen                   |
| `d`        | Schwierigkeit wechseln           |
| `q`        | Beenden (zeigt Statistik)        |
| Beliebig   | Reaktion nach "JETZT!" messen    |

## Spielablauf

1. Runde mit `s` oder ENTER starten
2. Warten (Punkte zeigen Fortschritt)
3. Bei **JETZT!** so schnell wie moeglich eine Taste druecken
4. Reaktionszeit wird in Millisekunden angezeigt
5. Vor "JETZT!" druecken = Fehlstart ("ZU FRUEH!")

## Bonusfeatures

- **Highscore**: Bestzeit wird gespeichert und im Menue angezeigt
- **Statistik**: Beim Beenden werden Bestzeit, Durchschnitt und Fehlstarts ausgegeben
- **Schwierigkeitsstufen**: 3 Stufen (Easy: 1-5s, Medium: 0.5-3s, Hard: 0.2-1.5s)
- **Anti-Cheat**: Reaktionszeiten unter 50 ms werden als unplausibel markiert
- **Live-Anzeige**: Spinner-Punkte waehrend der Wartezeit
- **Timeout**: Keine Reaktion innerhalb von 10s fuehrt zum Timeout

## Zeitquelle

**SysTick Timer** (ARM Cortex-M System Timer) mit 1 ms Aufloesung.
- Reload-Wert: 25000-1 (bei 25 MHz Systemtakt des MPS2-AN385)
- Interrupt-gesteuert: `SysTick_Handler` inkrementiert einen Millisekundenzaehler
- Wrap-around-sicher durch unsigned-Subtraktion (`now - start`)

## Architektur

Das Spiel ist als **nicht-blockierender Zustandsautomat** implementiert:

```
STATE_MENU  ->  STATE_WAITING  ->  STATE_REACT  ->  STATE_MENU
                     |                  |
                 (Fruehstart)       (Timeout)
                     v                  v
                 STATE_MENU         STATE_MENU
```

Die Hauptschleife pollt UART-Eingaben und Timer nicht-blockierend
und verarbeitet sie je nach aktuellem Zustand.

## Projektstruktur

```
src/
  main.c          Spiellogik (Zustandsautomat)
  uart_mps2.c     UART-Treiber (CMSDK APB UART, MPS2-AN385)
  timer_mps2.c    Timer-Treiber (SysTick, 25 MHz)
  rng.c           Zufallszahlengenerator (LCG)
  startup.s       Startup-Code + Interrupt-Vektortabelle
include/
  uart.h          UART-Interface
  timer.h         Timer-Interface
  rng.h           RNG-Interface
```
