### [Italiano](./README.md) | **English**

# 🖌 Paint Minimale

## 📑 Description

This project is a minimal recreation of paint with a start screen and 2 basic features:

- Draw by holding and moving the left mouse button
- Erase by clicking the right mouse button

## 📸 Screenshot

<img src="./src/assets/img/start_screen.png" alt="Start Screen">

<br>

<img src="./src/assets/img/main_screen.png" alt="Main Screen">

## ⚙️ Requirements

### WARNING: this project uses SFML 2.5.1

- Linux
    - SFML

- Windows
    - MinGW-w64
    - SFML

## 🛠️ Installation and Setup

### Linux

1. Ensure SFML 2.5.1 is installed. You can do this using your preferred package manager. For example, on Ubuntu, you can use:

   ```sh
   sudo apt install libsfml-dev
   ```

2. Clone this repository:

   ```sh
   git clone https://github.com/ZhoupengWu/Paint-minimale.git
   cd Paint-minimale
   ```

3. Compile the project:

   ```sh
   make all
   ```

4. Run the program:

   ```sh
   ./main
   ```

### Windows

1. Ensure MinGW-w64 and SFML 2.5.1 are installed

2. Clone this repository:

   ```sh
   git clone https://github.com/ZhoupengWu/Paint-minimale.git
   cd Paint-minimale
   ```

3. Change the SFML folder path in the `start.bat` file at line 13:

    ```bat
    set SFML_PATH=C:\SFML-2.5.1
    ```

4. Compile the project:

   ```sh
   start.bat
   ```

## 📜 License

**This project is licensed under the terms of the [Wu Zhoupeng License 1.0](./LICENSE.md)**