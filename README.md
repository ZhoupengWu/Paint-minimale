### **Italiano** | [English](./README_EN.md)

# 🖌 Paint Minimale

## 📑 Descrizione

Questo progetto ricrea paint super minimale con una schermata d'inizio e 2 funzionalità basilari:
    
- Disegna tenendo premuto e muovendo il tasto sinistro del mouse
- Cancella cliccando il tasto destro del mouse

## 📸 Screenshot

<img src="./src/assets/img/start_screen.png" alt="Start Screen">

<br>

<img src="./src/assets/img/main_screen.png" alt="Main Screen">

## ⚙️ Requisiti

### ATTENZIONE: questo progetto usa SFML 2.5.1

- Linux
    - SFML

- Windows
    - MinGW-w64
    - SFML

## 🛠️ Installazione e Setup

### Linux

1. Assicurati di avere installato SFML 2.5.1. Puoi farlo usando il tuo gestore di pacchetti preferito. Ad esempio, su Ubuntu, puoi usare:

   ```sh
   sudo apt install libsfml-dev
   ```

2. Clona questo repository:

   ```sh
   git clone https://github.com/ZhoupengWu/Paint-minimale.git
   cd Paint-minimale
   ```

3. Compila il progetto:

   ```sh
   make all
   ```

4. Esegui il programma:

   ```sh
   ./main
   ```

### Windows

1. Assicurati di avere installato MinGW-w64 e SFML 2.5.1

2. Clona questo repository:

   ```sh
   git clone https://github.com/ZhoupengWu/Paint-minimale.git
   cd Paint-minimale
   ```

3. Cambia il percorso della cartella SFML nel file `start.bat` alla riga 13:

    ```bat
    set SFML_PATH=C:\SFML-2.5.1
    ```

4. Compila il progetto:

   ```sh
   start.bat
   ```

## 📜 Licenza

**Questo progetto è sotto licenza dei termini di [Wu Zhoupeng License 1.0](./LICENSE.md)**