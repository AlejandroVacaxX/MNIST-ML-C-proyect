#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

enum class Estado {
  exito = 0,
  archivoVacio = -1,
  archivoNoEncontrado = 1,
  formatoInvalido = -3,
  vectorVacio = -4,
  errorFuncion = -5
};

struct Imagen {
  int etiqueta;
  std::vector<double> pixeles;
};

Estado readCSV(std::vector<double> &datos_parseados, std::vector<Imagen> datos);

int main() {
  std::vector<Imagen> datos;
  std::vector<double> normalizados_255;

  Estado vuelta = readCSV(normalizados_255, datos);
  if (vuelta != Estado::exito) {
    return 1;
  }
  for (int i = 0; i < datos.size(); i++) {
    std::cout << datos[i].etiqueta << std::endl;
    std::cout << "Pixeles: \t";
    for (double pixel : datos[i].pixeles) {
      std::cout << pixel << std::endl;
    }
    std::cout << std::endl;
  }

  return 0;
}

Estado readCSV(std::vector<double> &datos_parseados,
               std::vector<Imagen> datos) {

  int cont = 0;

  std::ifstream archivo("archive/mnist_train.csv");
  if (!archivo.is_open()) {
    std::cerr << "Archivo No encontrado";
    return Estado::archivoNoEncontrado;
  }
  // definimos las variables donde guardaremos los valores
  std::string linea;

  // me salto la primera linea del csv
  std::getline(archivo, linea);

  // iteramos sobre la linea
  while (cont < 6 && std::getline(archivo, linea)) {
    if (linea.empty())
      continue;

    std::stringstream ss(linea);
    std::string valor;

    // recorremos todo el valor hasta alcanzar la primera coma
    while (std::getline(ss, valor, ',')) {
      int contDeImagen = 0;
      // creare una imagen aux
      Imagen aux;
      // metemos el primer valor en el vector
      // significa que es la etiqueta
      if (contDeImagen == 1)
        aux.etiqueta = std::stoi(valor);

      aux.pixeles.push_back(std::stod(valor));
      datos.push_back(aux);
    }
    cont++;
  }
  archivo.close();

  return Estado::exito;
}
