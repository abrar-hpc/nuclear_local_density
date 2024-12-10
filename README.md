<!-- This markdown is inspired by the React Native Github Repository https://github.com/facebook/react-native -->
<h1 align="center">
  <a href=#>
    IPS-DEV Documentation
  </a>
</h1>

<p align="center">
  <strong>Local nuclear density</strong><br>
</p>

<p align="center">
  <a href="https://gitlab.pedago.ensiie.fr/aminta.diouf1/ips-dev/-/blob/main/LICENSE">
    <img src="https://img.shields.io/badge/license-MIT-blue.svg" alt="IPS-DEV is released under the MIT license." />
  </a>
  <a href="https://en.cppreference.com/w/cpp/11">
    <img src="https://img.shields.io/badge/c%2B%2B-11-green" alt="C++11 compliant." />
  </a>
  <a href="https://www.python.org/download/releases/3.0/">
    <img src="https://img.shields.io/badge/python-3.0%2B-blue" alt="Python 3.0+ compatible." />
  </a>
</p>

# Instructions to Compile the Project

Follow these steps to run the project:

1. **Clone the Repository**
    ```sh
    git clone git@gitlab.pedago.ensiie.fr:aminta.diouf1/nuclear_local_density.git
    cd nuclear_local_density
    ```

2. **Compile the Project**
    ```sh
    make
    ```
3. **Run the Project**
    ```sh
    ./build/main
    ```
4. **Generate the documentation**
    ```sh
    make doc
    # You can open the documentation by opening the doc.html (shortcut for /doc/html/index.html file)
    # or by serving the documentation using the following command
    python3 -m http.server --directory ./doc/html 8000
    ```

## Features

This project is a simulation of the nuclear local density. We use Laguerre generalized and Hermite polynomials to compute the nuclear local density and plot it using povray.

**Install required dependencies**
    ```sh
    make install-dev
    ```