#include <iostream>
#include <cmath>
#include <limits>
#include <iomanip>
#include <vector>
#include <map>
#include <numeric>

using namespace std;

// --- Funções de Utilitário ---

long double factorial(int n) {
    if (n < 0) return 0;
    if (n == 0) return 1;
    long double result = 1;
    for (int i = 1; i <= n; ++i) {
        result *= i;
    }
    return result;
}

unsigned long long combinations(int n, int k) {
    if (k < 0 || n < 0 || k > n) {
        return 0;
    }
    if (k > n / 2) {
        k = n - k;
    }
    unsigned long long result = 1;
    for (int i = 1; i <= k; ++i) {
        result = result * (n - i + 1) / i;
    }
    return result;
}

void clean_input_buffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// --- Funções de Cálculo da Calculadora ---

void calculateSimpleProbability() {
    double favorable, total;
    cout << "Digite o numero de casos favoraveis: ";
    while (!(cin >> favorable) || favorable < 0) {
        cout << "Entrada invalida. Digite um numero nao negativo: ";
        clean_input_buffer();
    }

    cout << "Digite o numero total de casos: ";
    while (!(cin >> total) || total <= 0) {
        cout << "Entrada invalida. Digite um numero positivo: ";
        clean_input_buffer();
    }

    if (favorable > total) {
         cout << "\nErro: O numero de casos favoraveis nao pode ser maior que o total." << endl;
         return;
    }

    double probability = favorable / total;
    cout << "\n--- Resultado ---" << endl;
    cout << "Probabilidade: " << fixed << setprecision(6) << probability << endl;
    cout << "Porcentagem: " << fixed << setprecision(2) << probability * 100 << "%" << endl;
}

void calculateCombinations() {
    int n, k;
    cout << "Digite o numero total de itens (n): ";
    while (!(cin >> n) || n < 0) {
        cout << "Entrada invalida. Digite um numero nao negativo: ";
        clean_input_buffer();
    }

    cout << "Digite o numero de escolhas (k): ";
    while (!(cin >> k) || k < 0) {
        cout << "Entrada invalida. Digite um numero nao negativo: ";
        clean_input_buffer();
    }

    if (k > n) {
        cout << "\nErro: k nao pode ser maior que n." << endl;
        return;
    }

    cout << "\n--- Resultado ---" << endl;
    cout << "Numero de combinacoes C(" << n << ", " << k << "): " << combinations(n, k) << endl;
}

void calculatePermutations() {
    int n, k;
    cout << "Digite o numero total de itens (n): ";
      while (!(cin >> n) || n < 0) {
        cout << "Entrada invalida. Digite um numero nao negativo: ";
        clean_input_buffer();
    }

    cout << "Digite o numero de escolhas (k): ";
    while (!(cin >> k) || k < 0) {
        cout << "Entrada invalida. Digite um numero nao negativo: ";
        clean_input_buffer();
    }

    if (k > n) {
        cout << "\nErro: k nao pode ser maior que n." << endl;
        return;
    }

    long double result = factorial(n) / factorial(n - k);
    cout << "\n--- Resultado ---" << endl;
    cout << "Numero de permutacoes P(" << n << ", " << k << "): " << fixed << setprecision(0) << result << endl;
}

void calculateBinomial() {
    int n, k;
    double p;
    cout << "Digite o numero de tentativas (n): ";
    while (!(cin >> n) || n < 0) {
        cout << "Entrada invalida. Digite um numero nao negativo: ";
        clean_input_buffer();
    }

    cout << "Digite o numero de sucessos (k): ";
    while (!(cin >> k) || k < 0) {
        cout << "Entrada invalida. Digite um numero nao negativo: ";
        clean_input_buffer();
    }

    cout << "Digite a probabilidade de sucesso (p, entre 0 e 1): ";
    while (!(cin >> p) || p < 0 || p > 1) {
        cout << "Entrada invalida. Digite um numero entre 0 e 1: ";
        clean_input_buffer();
    }

    if (k > n) {
        cout << "\nErro: O numero de sucessos (k) nao pode ser maior que o numero de tentativas (n)." << endl;
        return;
    }

    double prob = combinations(n, k) * pow(p, k) * pow(1 - p, n - k);
    cout << "\n--- Resultado ---" << endl;
    cout << "Probabilidade Binomial P(X=" << k << "): " << fixed << setprecision(6) << prob << endl;
    cout << "Porcentagem: " << fixed << setprecision(2) << prob * 100 << "%" << endl;
}

void calculateNormalCDF() {
    double x, mean, std_dev;
    cout << "Digite o ponto (x) para calcular P(X <= x): ";
    while (!(cin >> x)) {
        cout << "Entrada invalida. Digite um numero: ";
        clean_input_buffer();
    }

    cout << "Digite a media (μ): ";
    while (!(cin >> mean)) {
        cout << "Entrada invalida. Digite um numero: ";
        clean_input_buffer();
    }

    cout << "Digite o desvio padrao (σ): ";
    while (!(cin >> std_dev) || std_dev <= 0) {
        cout << "Entrada invalida. Digite um numero positivo: ";
        clean_input_buffer();
    }

    double prob = 0.5 * (1 + erf((x - mean) / (std_dev * sqrt(2.0))));
    cout << "\n--- Resultado ---" << endl;
    cout << "Probabilidade Normal Acumulada P(X <= " << x << "): " << fixed << setprecision(6) << prob << endl;
    cout << "Porcentagem: " << fixed << setprecision(2) << prob * 100 << "%" << endl;
}

void calculatePoisson() {
    int k;
    double lambda;
    cout << "Digite o numero de eventos (k): ";
    while (!(cin >> k) || k < 0) {
        cout << "Entrada invalida. Digite um numero inteiro nao negativo: ";
        clean_input_buffer();
    }

    cout << "Digite a taxa media de ocorrencia (λ): ";
    while (!(cin >> lambda) || lambda < 0) {
        cout << "Entrada invalida. Digite um numero nao negativo: ";
        clean_input_buffer();
    }

    double prob = (exp(-lambda) * pow(lambda, k)) / factorial(k);
    cout << "\n--- Resultado ---" << endl;
    cout << "Probabilidade de Poisson P(X=" << k << "): " << fixed << setprecision(6) << prob << endl;
    cout << "Porcentagem: " << fixed << setprecision(2) << prob * 100 << "%" << endl;
}

void calculateDiscreteDistribution() {
    int n;
    cout << "Digite o numero de resultados possiveis para a variavel: ";
    while(!(cin >> n) || n <= 0) {
        cout << "Entrada invalida. Digite um numero inteiro positivo: ";
        clean_input_buffer();
    }

    map<int, double> dist;
    double total_prob = 0;

    for (int i = 0; i < n; ++i) {
        int valor;
        double prob;
        cout << "\n--- Entrada " << i + 1 << " de " << n << " ---" << endl;
        cout << "Digite o valor do resultado (x): ";
        while(!(cin >> valor)) {
            cout << "Entrada invalida. Digite um numero inteiro: ";
            clean_input_buffer();
        }
        cout << "Digite a probabilidade P(x) [entre 0 e 1]: ";
        while(!(cin >> prob) || prob < 0 || prob > 1) {
            cout << "Entrada invalida. Digite um numero entre 0 e 1: ";
            clean_input_buffer();
        }
        dist[valor] = prob;
        total_prob += prob;
    }

    if (abs(total_prob - 1.0) > 1e-9) {
        cout << "\nErro: A soma das probabilidades (" << total_prob << ") nao e 1. Tente novamente." << endl;
        return;
    }

    double mean = 0.0;
    for (const auto& pair : dist) {
        mean += pair.first * pair.second;
    }

    double variance = 0.0;
    for (const auto& pair : dist) {
        variance += pow(pair.first - mean, 2) * pair.second;
    }

    double std_dev = sqrt(variance);

    cout << "\n--- Resultados da Distribuicao ---" << endl;
    cout << "Valor Esperado (Media): " << fixed << setprecision(4) << mean << endl;
    cout << "Variancia:              " << fixed << setprecision(4) << variance << endl;
    cout << "Desvio Padrao:          " << fixed << setprecision(4) << std_dev << endl;
}


// --- Função Principal (Menu) ---

void showMenu() {

    cout << "\n===== Calculadora de Probabilidades C++ =====" << endl;
    cout << "1. Probabilidade Simples" << endl;
    cout << "2. Combinacoes C(n, k)" << endl;
    cout << "3. Permutacoes P(n, k)" << endl;
    cout << "4. Distribuicao Binomial" << endl;
    cout << "5. Distribuicao Normal (Acumulada)" << endl;
    cout << "6. Distribuicao de Poisson" << endl;
    cout << "7. Distribuicao Discreta (Media, Variancia, DP)" << endl;
    cout << "0. Sair" << endl;
    cout << "===========================================" << endl;
    cout << "Escolha uma opcao: ";
}

int main() {
    // Imprime o desenho ASCII horizontal ao iniciar o programa
    cout << R"(
  ######      #######      #            ######      #    #      #           #######     ######     #######      ######      #######
 #      #    #     #      #           #      #      #    #      #           #     #     #     #    #     #      #     #     #     #
 #           #     #      #           #             #    #      #           #     #     #      #   #     #      #     #     #     #
 #           #######      #           #             #    #      #           #######     #      #   #######      ######      #######
 #           #     #      #           #             #    #      #           #     #     #     #    #     #      #    #      #     #
 #      #    #     #      #           #      #       #  #       #           #     #     #    #     #     #      #     #     #     #
  ######     #     #      #######      ######         ##        #######     #     #     #####      #######      #     #     #     #

)" << endl;

    int choice;
    do {
        showMenu();
        while (!(cin >> choice)) {
            cout << "Opcao invalida. Por favor, digite um numero do menu: ";
            clean_input_buffer();

        }

        switch (choice) {
            case 1: calculateSimpleProbability(); break;
            case 2: calculateCombinations(); break;
            case 3: calculatePermutations(); break;
            case 4: calculateBinomial(); break;
            case 5: calculateNormalCDF(); break;
            case 6: calculatePoisson(); break;
            case 7: calculateDiscreteDistribution(); break;
            case 0: cout << "Saindo da calculadora. Ate logo!" << endl; break;
            default: cout << "Opcao invalida. Tente novamente." << endl; break;
        }
        cout << endl;
    } while (choice != 0);
    system("cls")

    return 0;
}
