# Reflex Arena - Reaktionszeit-Spiel (Renode)

UART-basiertes Reaktionsspiel fuer ARM Cortex-M3, laeuft in **Renode** mit
interaktivem UART-Terminalfenster (Stellaris LM3S / PL011 UART, 16 MHz SysTick).

## Starten

```bash
# Bauen
make clean && make

# Ausfuehren (Renode)
make run
```

`make run` startet Renode, laedt die Platform-Beschreibung und oeffnet
automatisch ein interaktives UART-Terminalfenster in der Renode-GUI.

## Renode-Konfiguration

| Datei                       | Beschreibung                                   |
|-----------------------------|------------------------------------------------|
| `renode/reflex_arena.repl`  | Platform Description: CPU, NVIC, Flash, RAM, UART, SysCtl-Dummy |
| `renode/run.resc`           | Renode-Startskript: Maschine erzeugen, ELF laden, starten |

**Platform-Details:**
- CPU: Cortex-M3
- UART: PL011 @ 0x4000C000 (`sysbus.uart0`)
- SysTick: 16 MHz → `systickFrequency: 16000000` → 1 ms pro Tick
- Dummy-Memory bei 0x400FE000 (Stellaris SYSCTL_RCGC1) verhindert Bus-Fault beim UART-Init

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
- Reload-Wert: 16000-1 (bei 16 MHz Systemtakt)
- `systickFrequency: 16000000` in der `.repl` sorgt fuer korrekte Taktung in Renode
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
  uart.c          UART-Treiber (PL011 / Stellaris, 0x4000C000)
  timer.c         Timer-Treiber (SysTick, 16 MHz)
  rng.c           Zufallszahlengenerator (LCG)
  startup.s       Startup-Code + Interrupt-Vektortabelle
include/
  uart.h          UART-Interface
  timer.h         Timer-Interface
  rng.h           RNG-Interface
renode/
  reflex_arena.repl  Renode Platform Description
  run.resc           Renode Startskript
```
