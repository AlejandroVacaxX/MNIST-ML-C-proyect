#include <fstream>
#include <iostream>
#include <ostream>
#include <string>
#include <vector>

int readCSV();

int main() {
  std::cout << "Hello World" << std::endl;

  int num = 1;
  int entrada_usuario;
}

int readCSV() {
  std::ios in;
  std::stringstream s;
  std::string columna2, cont = 0;
  // definimos un puntero para movernos en el csv
  std::fstream puntero;
  puntero.open("mnist_train.csv", in);
  // definimos las variables donde guardaremos los valores
  std::vector<class Tp> columna;
  // mientras el puntero no salga de la fila iteramos
  std::string valor, linea, temp;
  while (puntero >> valor) {

    // vaciamos el vector de basura
    columna.clear();
    // obtenemos la primera linea
    std::getline(puntero, linea);
    // esto no se que hace
    std::stringstream s(linea);
    // recorremos todo el valor hasta alcanzar la primera coma
    while (std::getline(s, valor, ",")) {
      // metemos el primer valor en el vector
      columna.push_back(valor);
    }
    // hacemos un parseo porque es un numero, pero lo metimos como un String.
    columna2.stoi(columna[0]);
    // lo imprimimos
    std::cout << columna2[0];
  }
}
