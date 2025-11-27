#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

// inputDigitFromStream: считывание числа из потока
int inputDigitFromStream(std::istream& is, int& n);

// inputDataFromStream: считывание данных из указанного потокаф
void inputDataFromStream(std::istream& is, float** p, int n, int m);

// dayAverage: возвращает среднее значение температуры за день
float dayAverage(float* row, int h);

// overallAverage: возвращает среднее значение температуры за все дни
float overallAverage(float** p, int d, int h);

// showHotDays: выводит в стандартный поток вывода дни, в которые средняя
// температуры была больше общей средней
void showHotDays(float** p, int d, int h);

int main(int argc, char* argv[]) {
  int n, m;
  float** p;
  if (argc <= 1) {
    printf("=== Анализ сенсора ===\n");
    printf("Введите количество дней: ");
    if (inputDigitFromStream(std::cin, n)) return 1;
    printf("Введите количество измерений в дне: ");
    if (inputDigitFromStream(std::cin, m)) return 1;
    p = new float*[n];
    for (int i = 0; i < n; i++) *(p + i) = new float[m];
    // inputData(p, n);
    inputDataFromStream(std::cin, p, n, m);
  } else {
    std::ifstream file(*(argv + 1));
    if (!file.is_open()) {
      std::cerr << "Не удалось открыть файл" << std::endl;
      return 1;
    }
    if (!(file >> n) || n < 1) {
      std::cerr << "Некорректный ввод\n";
      return 1;
    }
    p = new float*[n];
    for (int i = 0; i < n; i++) *(p + i) = new float[m];
    inputDataFromStream(file, p, n, m);
  }

  std::cout << std::endl;

  showHotDays(p, n, m);

  for (int i = 0; i < n; i++) delete[] *(p + i);
  delete[] p;

  return 0;
}

int inputDigitFromStream(std::istream& is, int& n) {
  if (!(is >> n) || n < 1) {
    std::cerr << "Некорректный ввод\n";
    return 1;
  }
  return 0;
}

void inputDataFromStream(std::istream& is, float** p, int n, int m) {
  if (&is == &std::cin) is.ignore(1, '\n');
  for (int i = 0; i < n; i++) {
    if (&is == &std::cin) std::cout << "День " << i + 1 << ": ";
    int j = 0;
    float tmp;
    while (j < m) {
      std::string input;
      if (!std::getline(is, input)) {
        std::cerr << "Получены не все значения\n";
        exit(1);
      }

      std::istringstream iss(input);
      std::string str;
      while ((iss >> str) && (j < m)) {
        std::stringstream substr(str);
        float num;
        if (substr >> num) {
          if (num <= 50 && num >= -50) {
            *(*(p + i) + j) = num;
            ++j;
          } else {
            std::cerr << "Введенное число вне диапазона [ -50 ; 50 ]\n";
          }
        } else {
          std::cerr << "Введена последовательность, которая не может быть "
                       "конвертирована в числа\n";
        }
      }
      if (m - j > 0 && &is == &std::cin) {
        printf("Осталось ввести %d значений для %d дня\n", m - j, i + 1);
      }
    }
  }
}

float dayAverage(float* row, int h) {
  float ans = 0;
  for (int i = 0; i < h; i++) ans += *(row + i);
  return ans / h;
}

float overallAverage(float** p, int d, int h) {
  float ans = 0;
  for (int i = 0; i < d; i++) ans += dayAverage(*(p + i), h);
  return ans / d;
}

void showHotDays(float** p, int d, int h) {
  float overall = overallAverage(p, d, h);
  std::cout << "Общая средняя температура: " << overall << std::endl;
  std::cout << "Теплые дни" << std::endl;
  for (int i = 0; i < d; i++) {
    float av = dayAverage(*(p + i), h);
    if (av > overall)
      std::cout << "День " << i + 1 << " (среднее = " << av << ")" << std::endl;
  }
}
