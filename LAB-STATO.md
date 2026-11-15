# Laboratorio Windhawk — stato delle misure (2026-11-15)

Tutto quello che segue è **misurato sul runner**, non dedotto.

## Cosa funziona

| Fatto | Prova |
|---|---|
| Windhawk 2.0.0-alpha.8 installato con `/S /DEVTOOLS` | `installer rc=0`, `C:\Program Files\Windhawk\windhawk-cli.exe` presente |
| Mod installata dal CLI ufficiale | `windhawk-cli --json mod install --file` → `rc=0`, id `local@win8-charms-bar-recreation` |
| DLL della mod dentro il processo giusto | `mod DLL loaded: True` in `C:\Windows\explorer.exe -tool-mod "local@win8-charms-bar-recreation"` |
| La mod crea la sua UI | `WhCharmsBarPortRail`, `WhCharmsBarPortMenu`, `WhCharmsBarPortStartTip`, `WhCharmsBarPortClock` (nascoste) |
| Le impostazioni della scena arrivano alla mod | `mod settings write` → `activationMode: edgeOnly → edgeAndWinC` |
| Log della mod attivo a livello di config | `mod config set loggingEnabled true` → `false -> true` |
| Il cursore arriva sul bordo | `Cursor after the move to (1023, 384): (1023, 384)` |
| Gli hook d'input sono installabili | `WH_KEYBOARD_LL: installed=True`, `WH_MOUSE_LL: installed=True` |

## Cosa non funziona, e perché

1. **La cattura di `OutputDebugString` è rotta su questo runner.**
   Il listener gira in sessione 2 (come explorer), ma **non vede nemmeno il proprio
   messaggio**: `wb` contiene solo `self-pid=1088 session=2` e `self-test done`.
   Quindi `engine-logs.txt` vuoto non significa "l'engine non logga": significa che su
   questa macchina il buffer DBWIN è occupato da qualcun altro o non è utilizzabile.
   → Il log della mod e dell'engine **non è ottenibile qui**: non è un problema della mod.

2. **La barra non si apre**, né con la sosta sul bordo né con `Win+C` (modalità
   `edgeAndWinC`), pur essendo la mod caricata e la UI costruita.

## Importante: la mod è una *tool mod*

`Wh_ModInit` rilancia `explorer.exe -tool-mod "<id>"` e costruisce la barra **in quel
processo**, non nella shell principale. Quindi:

- due `explorer.exe` sono **normali** (shell + host della tool mod);
- vanno guardati i PID trovati per riga di comando, non "il primo explorer";
- chiudere l'host chiude la barra (era il bug del mio `restart` a explorer singolo).

## Verdetto attuale

`FAIL` con 4 asserzioni passate e 2 fallite (`bar-opens-on-hover`, `bar-opens-on-win-c`),
più `mod-created-its-windows` che passa. Un `PARTIAL` sarebbe più onesto se le due
asserzioni dipendessero *solo* dall'ambiente — ma gli hook risultano installabili, quindi
per ora restano `FAIL` legittimi.

## Controllo del 15 novembre: la Charms bar da sola

La domanda era se il file fuso avesse rotto la barra. La risposta e' no, e la prova e'
il controllo: la seconda mod (`iris` v0.6.8), **non modificata**, caricata da sola nella
stessa bench.

| Cosa | Mod fusa | `iris` da sola |
|---|---|---|
| Compila con la toolchain Windhawk | si | si |
| La DLL e' dentro explorer.exe | si (`mod_dll_loaded: true`) | si (`mod_dll_loaded: true`) |
| Finestra del menu Start creata | si (`Win81_Update3_StartMenu_WndClass`) | n/a (non la fa) |
| Finestra della Charms bar creata | no | **no** |

Quindi la barra non e' mai partita in questo ambiente, nemmeno nella sua forma originale:
non e' una regressione del merge, ed e' coerente con la misura precedente (`bar-opens-on-hover`
e `bar-opens-on-win-c` gia' FAIL). Il sospetto resta dentro l'avvio della barra, non nel
codice che disegna: la classe `Win8CharmsMod8102` non viene nemmeno registrata.

## Due errori di misura corretti oggi (non erano risultati sulla mod)

- **L'host della mod era la PowerShell della query.** Cercare `-tool-mod` nella riga di
  comando trovava la query stessa, che si auto-matcha; il controllo della DLL guardava un
  processo che non poteva averla, e riportava "non iniettata" anche quando lo era. Ora si
  cerca solo fra i processi di nome `explorer.exe`.
- **Il filtro delle classi conosceva solo la barra.** `enum_mod_windows` guardava
  `WhCharmsBar*`/`CharmsBar*`, quindi le finestre `Win81_Update3_*` del menu Start contavano
  come assenti. Ora comprende anche i prefissi del menu Start, e il report elenca ogni
  finestra della mod, visibile o no.

## Cosa resta da misurare

L'avvio della barra: `RegisterClassW(Win8CharmsMod8102)` non lascia traccia e nessuna
finestra compare. Serve una prova dall'interno del processo (la cattura OutputDebugString
non funziona su questo runner), oppure isolare `Bar_Init` in un mod di tre righe che
registri la classe e crei una finestra, per capire se fallisce la registrazione o il thread.
