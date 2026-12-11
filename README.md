# Windhawk AI Lab — Laboratorio Automatico (Zero Costi, Zero Carta di Credito)

Questo repository trasforma **GitHub Actions** (gratuito e illimitato sui repository pubblici, senza chiedere alcuna carta di credito) in un **banco di prova Windows automatico per intelligenze artificiali** (come Arena.ai Agent).

Ogni volta che tu o l'IA modificate il file `mods/active_mod.wh.cpp`:
1. GitHub accende una macchina virtuale **Windows (Build 26100)** nel cloud;
2. installa **Windhawk Portable** con il suo vero compilatore **Clang C++23**;
3. compila la mod `.wh.cpp` (salvando eventuali errori di compilazione);
4. avvia il desktop con `explorer.exe` e programmi di test, **inietta la mod**, muove il mouse / clicca sulla barra secondo lo scenario in `mods/scenario.json`;
5. cattura tutti i messaggi `Wh_Log(...)`, controlla nel Registro Eventi di Windows che `explorer.exe` non sia andato in crash e **scatta le foto `.png` reali dello schermo** (prima, durante l'uso e dopo la chiusura della mod);
6. pubblica automaticamente report, log e screenshot sul branch **`ci-results`**, così l'agente IA su Arena può leggerli e guardare le foto da solo per correggere i bug finché la mod non funziona!

---

## Setup unico in 3 minuti (senza carta di credito)

### 1. Crea il repository pubblico su GitHub
1. Vai su [github.com/new](https://github.com/new) (con un normale account gratuito registrato solo con email).
2. Dai un nome al repository (es. `windhawk-ai-lab`) e assicurati che sia selezionato **Public**.
3. Clicca **Create repository**.
4. Nella pagina che si apre, clicca su **uploading an existing file**, trascina dentro tutti i file estratti da `windhawk-ai-lab.zip` *(inclusa la cartella `.github`!)* e clicca **Commit changes**.
5. Vai nella scheda **Settings → Actions → General** del repository, scorri in fondo fino a **Workflow permissions**, seleziona **Read and write permissions** e clicca **Save** *(serve per permettere al workflow di salvare gli screenshot sul branch `ci-results`)*.

### 2. (Opzionale ma consigliato) Crea il Token limitato solo a questo repo per l'IA
Se vuoi che l'agente di Arena faccia **tutto da solo** (scrivere la mod → caricarla → aspettare 1 minuto → guardare gli screenshot → correggere gli errori in autonomia):
1. Vai nelle impostazioni del tuo profilo GitHub: **Settings → Developer settings → Personal access tokens → Fine-grained tokens → Generate new token**.
2. Sotto **Repository access** scegli **Only select repositories** e spunta **solo** `windhawk-ai-lab`.
3. Sotto **Repository permissions** metti su **Read and write**:
   - `Actions`
   - `Contents`
   - `Workflows`
4. Copia il token `github_pat_...` (puoi revocarlo quando vuoi con un clic).

---

## Come usarlo in chat con Arena.ai Agent

Una volta creato il repository, ti basta scrivere in chat su Arena qualcosa come:

> *"Ecco il mio laboratorio Windhawk: `https://github.com/TUO_NOME/windhawk-ai-lab` e il token `github_pat_...` (leggi `AGENTS.md` nel repo). Voglio creare una mod Windhawk per avere la barra delle applicazioni di Windows 10: scrivila in `mods/active_mod.wh.cpp`, falla girare su GitHub Actions, controlla gli screenshot su `ci-results` e sistemala finché non è perfetta."*

*(Anche **senza token**, puoi copiare tu il codice di una mod dentro `mods/active_mod.wh.cpp` direttamente dal browser su GitHub e poi dare a Arena solo il link pubblico `https://github.com/TUO_NOME/windhawk-ai-lab`: l'IA potrà comunque leggere da sola tutti i log e guardare tutti gli screenshot dal branch `ci-results`!)*


## Task Manager Restorer: multi-OS validation

See [the validation matrix, screenshots and reviewer notes](docs/taskmgr-validation.md)
for Windows 10 21H2 (user-tested), Server 2022 and Server 2025 (automated launch tests).
Windows 11 24H2 is also user-confirmed, with a user-provided screenshot (not an automated test).

## Task Manager Restorer screenshots

### Windows 11 24H2 — user-tested (Italian interface)

![Classic Task Manager on Windows 11 24H2](https://raw.githubusercontent.com/babamohammed2022/windhawk-ai-lab/ci-results/user-evidence/windows-11-24h2.png)

### Windows Server 2022 — automated launch test

![Classic Task Manager on Windows Server 2022](https://raw.githubusercontent.com/babamohammed2022/windhawk-ai-lab/ci-results/runs/48800646734/attempt-1/windhawk-test-results-windows-2022/taskmgr-launchtm.png)

### Windows Server 2025 — automated launch test

![Classic Task Manager on Windows Server 2025](https://raw.githubusercontent.com/babamohammed2022/windhawk-ai-lab/ci-results/runs/48800646734/attempt-1/windhawk-test-results-windows-2025/taskmgr-launchtm.png)

