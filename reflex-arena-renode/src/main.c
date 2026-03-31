/**
 * Reflex Arena - Reaktionszeit-Spiel
 *
 * Implementierung als nicht-blockierender Zustandsautomat.
 * Peripherie: UART (Ein-/Ausgabe), SysTick (Zeitmessung), Software-RNG.
 */

#include "uart.h"
#include "timer.h"
#include "rng.h"

/* ---------- Konfiguration ---------- */

#define MAX_ROUNDS       99
#define REACT_TIMEOUT_MS 10000
#define ANTI_CHEAT_MS    50
#define SPINNER_INTERVAL 400

/* ---------- Zustandsautomat ---------- */

typedef enum {
    STATE_MENU,
    STATE_WAITING,
    STATE_REACT,
    STATE_QUIT
} GameState;

/* ---------- Schwierigkeitsstufen ---------- */

typedef struct {
    uint32_t min_ms;
    uint32_t max_ms;
    const char *name;
} Difficulty;

static const Difficulty difficulties[] = {
    { 1000, 5000, "Easy"   },
    {  500, 3000, "Medium" },
    {  200, 1500, "Hard"   }
};
#define NUM_DIFFICULTIES 3

/* ---------- Spielzustand ---------- */

static GameState state;

/* Statistik */
static uint32_t rounds_played;
static uint32_t rounds_valid;
static uint32_t false_starts;
static uint32_t best_time;
static uint32_t total_reaction_ms;

/* Schwierigkeit */
static uint32_t difficulty;

/* Zustandsvariablen fuer aktive Runde */
static uint32_t wait_start;
static uint32_t wait_duration;
static uint32_t react_start;

/* Spinner / Live-Anzeige */
static uint32_t last_spinner_tick;

/* RNG Seed-Tracking */
static uint32_t rng_seeded;

/* ---------- Hilfsfunktionen ---------- */

/** Gibt eine vorzeichenlose Ganzzahl ueber UART aus. */
static void print_number(uint32_t num)
{
    char buf[12];
    int i = 0;

    if (num == 0) {
        uart_putc('0');
        return;
    }
    while (num > 0) {
        buf[i++] = '0' + (num % 10);
        num /= 10;
    }
    while (i > 0) {
        uart_putc(buf[--i]);
    }
}

/* ---------- UI-Ausgaben ---------- */

static void show_menu(void)
{
    uart_puts("\r\n=================================\r\n");
    uart_puts("       Reflex Arena v1.0\r\n");
    uart_puts("=================================\r\n");
    uart_puts("[s/ENTER] Start round\r\n");
    uart_puts("[h]       Help\r\n");
    uart_puts("[d]       Difficulty (");
    uart_puts(difficulties[difficulty].name);
    uart_puts(")\r\n");
    uart_puts("[q]       Quit & Statistics\r\n");

    if (best_time != 0xFFFFFFFF) {
        uart_puts("Highscore: ");
        print_number(best_time);
        uart_puts(" ms\r\n");
    }
    uart_puts("> ");
}

static void show_help(void)
{
    uart_puts("\r\n=== HILFE ===\r\n");
    uart_puts("Druecke [s] oder ENTER um eine Runde zu starten.\r\n");
    uart_puts("Warte auf 'JETZT!' und druecke dann so schnell\r\n");
    uart_puts("wie moeglich eine beliebige Taste.\r\n");
    uart_puts("Drueckst du VOR 'JETZT!' zaehlt es als Fehlstart.\r\n");
    uart_puts("Mit [d] wechselst du die Schwierigkeit.\r\n");
    uart_puts("Mit [q] beendest du das Spiel und siehst\r\n");
    uart_puts("deine Statistik.\r\n");
}

static void show_statistics(void)
{
    uart_puts("\r\n=== STATISTIK ===\r\n");

    uart_puts("Gespielte Runden: ");
    print_number(rounds_played);
    uart_puts("\r\n");

    uart_puts("Gueltige Runden:  ");
    print_number(rounds_valid);
    uart_puts("\r\n");

    uart_puts("Fehlstarts:       ");
    print_number(false_starts);
    uart_puts("\r\n");

    if (rounds_valid > 0) {
        uart_puts("Bestzeit:         ");
        print_number(best_time);
        uart_puts(" ms\r\n");

        uart_puts("Durchschnitt:     ");
        print_number(total_reaction_ms / rounds_valid);
        uart_puts(" ms\r\n");
    }
}

/* ---------- Spiellogik ---------- */

/** Startet eine neue Runde: RNG seeden, Wartezeit berechnen. */
static void start_round(void)
{
    /*
     * RNG-Seed: Beim ersten Mal mit timer_get_ms() initialisieren.
     * Da der Benutzer zuvor Tasten gedrueckt hat, ist der Timer-Wert
     * nicht mehr vorhersagbar. Bei weiteren Runden mischen wir den
     * aktuellen Timer-Wert mit dem bisherigen RNG-State.
     */
    if (!rng_seeded) {
        rng_init(timer_get_ms());
        rng_seeded = 1;
    } else {
        rng_init(rng_get() ^ timer_get_ms());
    }

    rounds_played++;
    wait_duration = rng_range(difficulties[difficulty].min_ms,
                              difficulties[difficulty].max_ms);
    wait_start       = timer_get_ms();
    last_spinner_tick = wait_start;

    uart_puts("\r\nRunde ");
    print_number(rounds_played);
    uart_puts(" - Mach dich bereit");

    state = STATE_WAITING;
}

/** Verarbeitet ein gueltiges Reaktionsergebnis. */
static void handle_reaction(uint32_t reaction_ms)
{
    uart_puts("Reaktionszeit: ");
    print_number(reaction_ms);
    uart_puts(" ms\r\n");

    /* Anti-Cheat */
    if (reaction_ms < ANTI_CHEAT_MS) {
        uart_puts("(Unplausibel schnell - moeglicherweise Cheat!)\r\n");
    }

    /* Statistik aktualisieren */
    if (rounds_valid < MAX_ROUNDS) {
        total_reaction_ms += reaction_ms;
    }
    rounds_valid++;

    if (reaction_ms < best_time) {
        best_time = reaction_ms;
        uart_puts("*** NEUE BESTZEIT! ***\r\n");
    }
}

/* ---------- Hauptprogramm (Zustandsautomat) ---------- */

int main(void)
{
    /* Peripherie initialisieren */
    uart_init();
    timer_init();

    /* Spielzustand initialisieren */
    state             = STATE_MENU;
    best_time         = 0xFFFFFFFF;
    rounds_played     = 0;
    rounds_valid      = 0;
    false_starts      = 0;
    total_reaction_ms = 0;
    difficulty        = 0;
    rng_seeded        = 0;

    uart_puts("\r\nWillkommen bei Reflex Arena!\r\n");
    show_menu();

    /* Hauptschleife: nicht-blockierender Zustandsautomat */
    while (state != STATE_QUIT) {

        /* Nicht-blockierendes Lesen der UART-Eingabe */
        char c = 0;
        if (uart_has_data()) {
            c = uart_getc();
        }

        uint32_t now = timer_get_ms();

        switch (state) {

        /* -------- MENU -------- */
        case STATE_MENU:
            if (c == 's' || c == 'S' || c == '\r' || c == '\n') {
                start_round();
            } else if (c == 'h' || c == 'H') {
                show_help();
                show_menu();
            } else if (c == 'd' || c == 'D') {
                difficulty = (difficulty + 1) % NUM_DIFFICULTIES;
                uart_puts("\r\nSchwierigkeit: ");
                uart_puts(difficulties[difficulty].name);
                uart_puts("\r\n");
                show_menu();
            } else if (c == 'q' || c == 'Q') {
                show_statistics();
                uart_puts("\r\nAuf Wiedersehen!\r\n");
                state = STATE_QUIT;
            }
            /* Unbekannte Zeichen werden stillschweigend ignoriert */
            break;

        /* -------- WAITING (zufaellige Verzoegerung) -------- */
        case STATE_WAITING:
            if (c != 0) {
                /* Fruehstart erkannt */
                false_starts++;
                uart_puts("\r\n*** ZU FRUEH! ***\r\n");
                uart_puts("Runde ungueltig.\r\n");
                state = STATE_MENU;
                show_menu();
            } else if ((now - wait_start) >= wait_duration) {
                /* Wartezeit abgelaufen -> JETZT! */
                uart_puts("\r\n\r\n*** JETZT! ***\r\n");
                react_start = timer_get_ms();
                state = STATE_REACT;
            } else {
                /* Live-Anzeige: Spinner-Punkte waehrend der Wartezeit */
                if ((now - last_spinner_tick) >= SPINNER_INTERVAL) {
                    uart_putc('.');
                    last_spinner_tick = now;
                }
            }
            break;

        /* -------- REACT (Reaktionszeit messen) -------- */
        case STATE_REACT:
            if (c != 0) {
                /* Taste gedrueckt -> Reaktionszeit berechnen */
                uint32_t reaction_ms = now - react_start;
                handle_reaction(reaction_ms);
                state = STATE_MENU;
                show_menu();
            } else if ((now - react_start) > REACT_TIMEOUT_MS) {
                /* Timeout: zu langsam */
                uart_puts("\r\nTimeout! Zu langsam.\r\n");
                state = STATE_MENU;
                show_menu();
            }
            break;

        case STATE_QUIT:
            break;
        }
    }

    /* Endlos-Halt nach Spielende */
    while (1) {
        /* leer */
    }

    return 0;
}
