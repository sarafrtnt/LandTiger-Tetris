\# LandTiger Tetris



!\[Language](https://img.shields.io/badge/Language-C-blue)

!\[Architecture](https://img.shields.io/badge/Architecture-ARM%20Cortex--M3-red)

!\[MCU](https://img.shields.io/badge/MCU-LPC1768-orange)

!\[IDE](https://img.shields.io/badge/IDE-Keil%20uVision-green)

!\[Platform](https://img.shields.io/badge/Platform-LandTiger-lightgrey)



\[English](#english) | \[Italiano](#italiano)



\---



\## English



\### Overview



An embedded implementation of the classic Tetris game, developed for the LandTiger board equipped with an LPC1768 ARM Cortex-M3 microcontroller.



The project was developed as an individual assignment for the Computer Architectures course at Politecnico di Torino during the academic year 2025/2026.



The main objective was to develop a playable embedded application by integrating hardware peripherals, interrupt-driven programming, timer-based scheduling and LCD graphics.



Development and testing were performed using the LandTiger emulator within Keil µVision.



\### Features



\- 20 × 10 playing field

\- Seven standard tetromino shapes

\- Pseudorandom tetromino generation

\- Horizontal movement and clockwise rotation

\- Automatic falling mechanics

\- Soft drop and hard drop

\- Collision detection

\- Single and multiple line clearing

\- Score and high score management

\- Cleared line counter

\- Start, pause and resume functionality

\- Game-over detection and restart

\- Push-button debouncing



\### Game controls



| Input | Action |

|---|---|

| KEY1 | Start / Pause / Resume |

| KEY2 | Hard drop |

| Joystick Left | Move left |

| Joystick Right | Move right |

| Joystick Up | Rotate clockwise |

| Joystick Down | Soft drop |



\### Technologies



| Technology | Purpose |

|---|---|

| C | Application logic and peripheral management |

| ARM Assembly | Microcontroller startup code |

| ARM Cortex-M3 | Processor architecture |

| NXP LPC1768 | Target microcontroller |

| Keil µVision | Development and debugging environment |

| LandTiger emulator | Peripheral and board simulation |

| CMSIS | Cortex-M peripheral access |

| GLCD | Graphical interface and game rendering |

| ADC | Pseudorandom generator initialization |

| Hardware timers | Periodic game execution |

| External interrupts | Push-button input handling |



\### Project structure



&#x20;   LandTiger-Tetris/

&#x20;   ├── ProgettoTetris/

&#x20;   │   ├── DebugConfig/

&#x20;   │   ├── RTE/

&#x20;   │   ├── Source/

&#x20;   │   │   ├── adc/

&#x20;   │   │   ├── button\_EXINT/

&#x20;   │   │   ├── CMSIS\_core/

&#x20;   │   │   ├── game/

&#x20;   │   │   ├── GLCD/

&#x20;   │   │   ├── joystick/

&#x20;   │   │   ├── led/

&#x20;   │   │   ├── RIT/

&#x20;   │   │   ├── timer/

&#x20;   │   │   ├── TouchPanel/

&#x20;   │   │   ├── sample.c

&#x20;   │   │   ├── shared.h

&#x20;   │   │   ├── startup\_LPC17xx.s

&#x20;   │   │   └── system\_LPC17xx.c

&#x20;   │   ├── sample.uvoptx

&#x20;   │   └── sample.uvprojx

&#x20;   └── README.md



\### Software architecture



The application separates game logic, graphical rendering and peripheral management into dedicated modules.



| Module | Responsibility |

|---|---|

| field.c | Playing field and line management |

| tetromino.c | Tetromino representation and mechanics |

| graphics.c | LCD rendering |

| sprites.c | Graphical game elements |

| input\_handler.c | Game input management |

| sample.c | Application entry point |

| timer/ | Timer configuration and interrupt handling |

| button\_EXINT/ | External push-button interrupts |

| joystick/ | Joystick management |

| adc/ | Analog-to-digital conversion |



\### Timer configuration



Timer0 generates periodic interrupts every 50 ms, providing the timing basis for the application.



The original submission documents the following configuration:



| Parameter | Value |

|---|---:|

| Peripheral clock (PCLK) | 25 MHz |

| Prescaler (PR) | 2499 |

| Match register (MR0) | 499 |

| Timer counter period | 0.1 ms |

| Configured interrupt period | 50 ms |



The documented timing calculation is:



&#x20;   Timer tick = (2499 + 1) / 25,000,000

&#x20;              = 0.1 ms



&#x20;   Interrupt period = 500 × 0.1 ms

&#x20;                    = 50 ms



The TIM0 scaling option in the LandTiger emulator is enabled to synchronize timer execution with emulator time.



\### Pseudorandom tetromino generation



The pseudorandom number generator is initialized through the `init\_random\_seed()` function, using a value sampled from the ADC.



This approach is intended to reduce repetitive tetromino sequences across program executions by using variations in analog input as an initial seed.



It is not intended to provide cryptographically secure randomness.



\### Debugging



The following variables can be monitored using the Keil Watch window:



| Variable | Description |

|---|---|

| down\_1, down\_2 | Push-button debouncing state |

| pauseFlag | Game pause state |

| gameOver | Game-over state |

| current | Active tetromino state |

| score | Current score |

| linesCleared | Number of cleared lines |

| highScore | Highest score |



\### Getting started



\#### Requirements



\- Keil µVision

\- Compatible ARM development toolchain

\- LPC1768 device support

\- LandTiger emulator



\#### Build and run



1\. Clone or download the repository.

2\. Open `ProgettoTetris/sample.uvprojx` in Keil µVision.

3\. Select the `SW\_Debug` compilation target.

4\. Build the project.

5\. Start a debug session.

6\. Open the LandTiger emulator peripheral window.

7\. Open the emulator settings and enable \*\*Scale timers to emulator time\*\* for TIM0.

8\. Run the application.

9\. Press KEY1 to start playing.



The original project was developed and tested using the emulator rather than the physical board.



\### Project scope



This repository preserves the first academic submission (Extrapoint 1), focusing on the core Tetris gameplay and embedded programming.



Advanced features from Extrapoint 2, including potentiometer-based speed adjustment, power-ups, random malus lines and audio playback, are outside the scope of this version.



\### Academic context and credits



\- University: Politecnico di Torino

\- Course: Computer Architectures

\- Academic year: 2025/2026

\- Project type: Individual academic assignment



The project uses peripheral drivers, startup code and supporting libraries provided through the academic development template.



Third-party copyright notices are retained in the corresponding source files. ARM CMSIS components are subject to their respective licenses.



The game-specific implementation represents the author's academic contribution.



\### Use of AI



As declared in the original submission, ChatGPT was used as troubleshooting support to understand technical issues and identify possible solutions, with particular attention to gameplay and code optimization.



\---



\## Italiano



\### Panoramica



Implementazione embedded del classico gioco Tetris, sviluppata per la scheda LandTiger, equipaggiata con il microcontrollore LPC1768 basato su architettura ARM Cortex-M3.



Il progetto è stato sviluppato individualmente per il corso di Architetture dei Sistemi di Elaborazione del Politecnico di Torino, nell'anno accademico 2025/2026.



L'obiettivo principale consiste nella realizzazione di un'applicazione embedded giocabile attraverso l'integrazione delle periferiche hardware, la programmazione basata su interrupt, la gestione temporale e il rendering grafico su display LCD.



Lo sviluppo e il testing sono stati effettuati utilizzando l'emulatore LandTiger nell'ambiente Keil µVision.



\### Funzionalità



\- Campo di gioco 20 × 10

\- Sette tipologie di tetramini

\- Generazione pseudocasuale dei pezzi

\- Movimento orizzontale e rotazione

\- Caduta automatica

\- Soft drop e hard drop

\- Rilevamento delle collisioni

\- Eliminazione di righe singole e multiple

\- Gestione del punteggio e del record

\- Conteggio delle righe eliminate

\- Avvio, pausa e ripresa della partita

\- Gestione del game over e riavvio

\- Debouncing dei pulsanti



\### Controlli



| Input | Azione |

|---|---|

| KEY1 | Avvio / Pausa / Ripresa |

| KEY2 | Hard drop |

| Joystick sinistra | Movimento a sinistra |

| Joystick destra | Movimento a destra |

| Joystick su | Rotazione in senso orario |

| Joystick giù | Soft drop |



\### Tecnologie utilizzate



\- Linguaggio C

\- ARM Assembly

\- ARM Cortex-M3

\- Microcontrollore NXP LPC1768

\- Keil µVision

\- Emulatore LandTiger

\- CMSIS

\- Display GLCD

\- ADC

\- Timer hardware

\- Interrupt esterni



\### Architettura software



Il progetto separa la logica di gioco, la rappresentazione grafica e la gestione delle periferiche in moduli dedicati.



La directory `Source/game/` contiene i sorgenti relativi al campo di gioco, ai tetramini, al rendering grafico e alla gestione degli input.



Le altre directory contengono i moduli dedicati alla configurazione e alla gestione delle periferiche del microcontrollore.



\### Configurazione temporale



Timer0 è configurato per generare interrupt periodici ogni 50 ms, secondo la configurazione documentata nella consegna originale.



| Parametro | Valore |

|---|---:|

| Clock della periferica | 25 MHz |

| Prescaler | 2499 |

| Match Register MR0 | 499 |

| Periodo del contatore | 0,1 ms |

| Periodo di interrupt configurato | 50 ms |



Nell'emulatore è abilitata l'opzione \*\*Scale timers to emulator time\*\* per TIM0, così da sincronizzare l'esecuzione del timer con il tempo dell'emulatore.



\### Generazione pseudocasuale



La funzione `init\_random\_seed()` inizializza il generatore pseudocasuale mediante una lettura dell'ADC.



Questa scelta mira a ridurre la ripetitività delle sequenze di tetramini generate nei diversi avvii del programma, sfruttando le variazioni del segnale analogico.



\### Debugging



Durante l'esecuzione è possibile monitorare le variabili `down\_1`, `down\_2`, `pauseFlag`, `gameOver`, `current`, `score`, `linesCleared` e `highScore` attraverso la finestra Watch di Keil.



Questo permette di osservare il debouncing dei pulsanti, le transizioni di stato, il comportamento del tetramino attivo e l'aggiornamento del punteggio.



\### Compilazione ed esecuzione



1\. Clonare o scaricare il repository.

2\. Aprire `ProgettoTetris/sample.uvprojx` in Keil µVision.

3\. Selezionare il target `SW\_Debug`.

4\. Compilare il progetto.

5\. Avviare una sessione di debug.

6\. Aprire la finestra dell'emulatore LandTiger.

7\. Abilitare nelle impostazioni lo scaling temporale per TIM0.

8\. Avviare l'esecuzione.

9\. Premere KEY1 per iniziare la partita.



\### Ambito del progetto



Il repository conserva la versione relativa alla prima consegna accademica (Extrapoint 1).



Le funzionalità aggiuntive previste dall'Extrapoint 2, tra cui regolazione della velocità mediante potenziometro, power-up, malus e riproduzione musicale, non rientrano nell'ambito di questa versione.



\### Contesto accademico e crediti



\- Università: Politecnico di Torino

\- Corso: Architetture dei Sistemi di Elaborazione

\- Anno accademico: 2025/2026

\- Tipologia: Progetto individuale



Il progetto utilizza driver, codice di startup e librerie di supporto provenienti dal template didattico.



Le dichiarazioni di copyright dei componenti di terze parti sono mantenute nei rispettivi file sorgente. I componenti CMSIS sono soggetti alle rispettive licenze.



\### Utilizzo dell'intelligenza artificiale



Come dichiarato nella consegna originale, ChatGPT è stato utilizzato come supporto per la comprensione delle problematiche tecniche e l'individuazione di possibili soluzioni, con particolare attenzione alla giocabilità e all'ottimizzazione del codice.

