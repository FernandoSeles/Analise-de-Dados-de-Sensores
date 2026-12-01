#include <iostream>
#include <fstream>
#include <cstring>
#include <ctime>
#include <sstream>
#include <string>

using namespace std;

struct Leitura {
    string nomeTeste;
    tm dataHora;
    float temp, umid, pressao;
};

bool ler_dataHora(istream& in, tm& dataHora) {
/* istream é uma classe que representa um fluxo de entrada que admite diferentes fontes.
Tanto de teclado, quanto de arquivos */

    int mes;
    dataHora = tm{}; // Essa linha inicializa todos os campos numéricos da struct tm com zero.

    if (!(in >> dataHora.tm_mday >> mes >> dataHora.tm_year >> dataHora.tm_hour)) return false;
    // Verifica se a leitura não foi bem-sucedida. Se falhar, a função executa return false; e termina imediatamente.

    dataHora.tm_mon = mes - 1;
    dataHora.tm_year = dataHora.tm_year - 1900;

    return true;
}

string formatar_data(tm dataHora) {
    char texto[50];
    strftime(texto, 50, "%d/%m/%Y %Hh", &dataHora);
    return texto;
}

bool ler_leitura(istream& in, Leitura& leitura) {
    // & garante passagem por referência

    string linha, data, hora;
    string temperatura, umidade, pressao;

    while (getline(in, linha)) {
        stringstream campos(linha); /* stringstream transforma o conteúdo da linha em um fluxo de
                                      entrada permitindo ler cada dado através do delimitador (',') do getline*/

        getline(campos, leitura.nomeTeste, ',');

        if (leitura.nomeTeste == "Nome" || linha.empty()) continue; // Verifica se está lendo o cabeçalho
        // O continue faz o programa ignorar aquela linha e voltar ao início do while para ler a próxima

        getline(campos, data, ',');
        getline(campos, hora, ',');
        getline(campos, temperatura, ',');
        getline(campos, umidade, ',');
        getline(campos, pressao);

        int dia, mes, ano;
        char barra1, barra2;

        /* stringstream pode ser utilizado, também, para converter strings em outros tipos, como int.
           Isso é efetuado a seguir. */
        stringstream fluxo_data(data);

        if (!(fluxo_data >> dia >> barra1 >> mes >> barra2 >> ano)) return false;

        leitura.dataHora = tm{};
        leitura.dataHora.tm_mday = dia;
        leitura.dataHora.tm_mon = mes - 1;
        leitura.dataHora.tm_year = ano - 1900;

        stringstream fluxo_hora(hora);
        if (!(fluxo_hora >> leitura.dataHora.tm_hour)) return false;

        stringstream fluxo_temp(temperatura);
        stringstream fluxo_umid(umidade);
        stringstream fluxo_pressao(pressao);

        if (!(fluxo_temp >> leitura.temp)) return false;
        if (!(fluxo_umid >> leitura.umid)) return false;
        if (!(fluxo_pressao >> leitura.pressao)) return false;

        return true;
    }

    return false;
}

// Compara duas datas: retorna -1 se a primeira for anterior, 1 se for posterior e 0 se forem iguais.
int comparar_datas(tm a, tm b) {
    if (a.tm_year != b.tm_year) return (a.tm_year < b.tm_year) ? -1 : 1;
    if (a.tm_mon != b.tm_mon) return (a.tm_mon < b.tm_mon) ? -1 : 1;
    if (a.tm_mday != b.tm_mday) return (a.tm_mday < b.tm_mday) ? -1 : 1;
    if (a.tm_hour != b.tm_hour) return (a.tm_hour < b.tm_hour) ? -1 : 1;
    return 0;
}

// Redimensionamento do vetor dinâmico de structs Leitura.
void redimensionar(Leitura*& v, int tamanhoAtual, int novoTamanho) {
    Leitura* novoVetor = new Leitura[novoTamanho];

    for (int i = 0; i < tamanhoAtual; i++) {
        novoVetor[i] = v[i];
    }

    delete[] v;
    v = novoVetor;
}

// Ordena o vetor de structs pela data e hora, da mais antiga para a mais recente.
void ordenar_vetor_por_data(Leitura* vetor, int n) {
    for (int i = 1; i < n; i++) {
        Leitura atual = vetor[i];
        int j = i - 1;

        while (j >= 0 && comparar_datas(vetor[j].dataHora, atual.dataHora) > 0) {
            vetor[j + 1] = vetor[j];
            j--;
        }

        vetor[j + 1] = atual;
    }
}

// Carrega todas as leituras do CSV para o vetor dinâmico.
void carregar_leituras(Leitura*& vetor, int& n, int& capacidade) {
    n = 0;
    capacidade = 2;
    vetor = new Leitura[capacidade];

    ifstream entrada("../dados.csv");
    if (!entrada.is_open()) return;

    Leitura leitura;
    while (ler_leitura(entrada, leitura)) {
        if (n == capacidade) {
            capacidade *= 2;
            redimensionar(vetor, n, capacidade);
        }

        vetor[n] = leitura;
        n++;
    }

    entrada.close();
    ordenar_vetor_por_data(vetor, n);
}

// Salva no CSV todas as leituras do vetor, que já deve estar ordenado por data.
void inserir_leituras(Leitura* vetor, int n) {
    ofstream saida("../dados.csv");

    if (!saida.is_open()) {
        cout << "Erro ao abrir dados.csv!" << endl;
        return;
    }

    // Criação de cabeçalho
    saida << "Nome,Data,Hora,Temperatura,Umidade,Pressao" << endl;

    for (int i = 0; i < n; i++) {
        saida << vetor[i].nomeTeste << ",";
        saida << vetor[i].dataHora.tm_mday << "/" << vetor[i].dataHora.tm_mon + 1 << "/" << vetor[i].dataHora.tm_year + 1900 << ",";
        saida << vetor[i].dataHora.tm_hour << ",";
        saida << vetor[i].temp << ",";
        saida << vetor[i].umid << ",";
        saida << vetor[i].pressao << endl;
    }

    saida.close();
}

void exibir_leituras(Leitura* vetor, int n) {
    for (int i = 0; i < n; i++) {
        cout << "Nome do teste: " << vetor[i].nomeTeste << endl;
        cout << "Data: " << formatar_data(vetor[i].dataHora) << endl;
        cout << "Temperatura: " << vetor[i].temp << " graus Celsius" << endl;
        cout << "Umidade: " << vetor[i].umid << " %" << endl;
        cout << "Pressao: " << vetor[i].pressao << " atm" << endl << endl;
    }
}

// Detecta leituras com valores fora dos limites definidos.
void detectar_anomalias(Leitura* vetor, int n) {
    bool encontrou = false;
    int quantidade = 0;

    cout << "===== DETECCAO DE ANOMALIAS =====" << endl;

    if (n == 0) {
        cout << "Nenhuma leitura cadastrada!" << endl;
        return;
    }

    for (int i = 0; i < n; i++) {
        bool anomalia = false;

        // Verifica se a temperatura esta fora do intervalo de -10 a 50 graus.
        if (vetor[i].temp < -10 || vetor[i].temp > 50) {
            if (!anomalia) {
                cout << endl << "Leitura suspeita encontrada:" << endl;
                cout << "Nome do teste: " << vetor[i].nomeTeste << endl;
                cout << "Data: " << formatar_data(vetor[i].dataHora) << endl;
            }

            cout << "Temperatura anormal: "
                 << vetor[i].temp << " graus Celsius" << endl;
            anomalia = true;
        }

        // Verifica se a umidade esta fora do intervalo de 0 a 100%.
        if (vetor[i].umid < 0 || vetor[i].umid > 100) {
            if (!anomalia) {
                cout << endl << "Leitura suspeita encontrada:" << endl;
                cout << "Nome do teste: " << vetor[i].nomeTeste << endl;
                cout << "Data: " << formatar_data(vetor[i].dataHora) << endl;
            }

            cout << "Umidade anormal: " << vetor[i].umid << " %" << endl;
            anomalia = true;
        }

        // Verifica se a pressao esta fora do intervalo de 0.8 a 1.2 atm.
        if (vetor[i].pressao < 0.8 || vetor[i].pressao > 1.2) {
            if (!anomalia) {
                cout << endl << "Leitura suspeita encontrada:" << endl;
                cout << "Nome do teste: " << vetor[i].nomeTeste << endl;
                cout << "Data: " << formatar_data(vetor[i].dataHora) << endl;
            }

            cout << "Pressao anormal: " << vetor[i].pressao << " atm" << endl;
            anomalia = true;
        }

        if (anomalia) {
            encontrou = true;
            quantidade++;
        }
    }

    if (!encontrou) {
        cout << "Nenhuma anomalia encontrada!" << endl;
    } else {
        cout << endl << "Total de leituras suspeitas: "
             << quantidade << endl;
    }
}

// Recursão
float soma_recursiva(float* v, int n) {
    if (n == 0) return 0;
    return v[n-1] + soma_recursiva(v, n-1);
}

// Redimensionamento de vetor dinâmico
void redimensionar(float*& v, int tamanhoAtual, int novoTamanho) {
    float* novoVetor = new float[novoTamanho];

    for (int i = 0; i < tamanhoAtual; i++) {
        novoVetor[i] = v[i];
    }

    delete[] v;
    v = novoVetor;
}

// Alocação dinâmica
float* carregar_temperaturas(int& n) {
    Leitura leitura;
    n = 0;

    int capacidade = 2;
    ifstream entrada("../dados.csv");

    if (!entrada.is_open()) return nullptr;

    float* v = new float[capacidade];

    while (ler_leitura(entrada, leitura)) {
        if (n == capacidade) {
            capacidade *= 2;
            redimensionar(v, n, capacidade);
        }

        v[n] = leitura.temp;
        n++;
    }

    entrada.close();

    if (n == 0) {
        delete[] v;
        return nullptr;
    }

    return v;
}

// Carrega temperaturas, umidades e pressões em três vetores dinâmicos.
// Essa função é utilizada para calcular as três médias.
void carregar_dados(float*& temperaturas, float*& umidades, float*& pressoes, int& n) {
    Leitura leitura;
    n = 0;

    int capacidade = 2;
    ifstream entrada("../dados.csv");

    if (!entrada.is_open()) {
        temperaturas = nullptr;
        umidades = nullptr;
        pressoes = nullptr;
        return;
    }

    temperaturas = new float[capacidade];
    umidades = new float[capacidade];
    pressoes = new float[capacidade];

    while (ler_leitura(entrada, leitura)) {
        if (n == capacidade) {
            capacidade *= 2;
            redimensionar(temperaturas, n, capacidade);
            redimensionar(umidades, n, capacidade);
            redimensionar(pressoes, n, capacidade);
        }

        temperaturas[n] = leitura.temp;
        umidades[n] = leitura.umid;
        pressoes[n] = leitura.pressao;
        n++;
    }

    entrada.close();

    if (n == 0) {
        delete[] temperaturas;
        delete[] umidades;
        delete[] pressoes;

        temperaturas = nullptr;
        umidades = nullptr;
        pressoes = nullptr;
    }
}

// Calcula as três médias com a função recursiva e salva em medias.txt.
void calcular_medias() {
    // Declara três ponteiros para armazenar os vetores dinâmicos.
    float* temperaturas;
    float* umidades;
    float* pressoes;
    int n; // Quantidade de leituras encontradas no arquivo.

    // Carrega os dados do arquivo para os três vetores.
    carregar_dados(temperaturas, umidades, pressoes, n);

    // Verifica se existem leituras para calcular as médias.
    if (n == 0) {
        cout << "Nenhuma leitura encontrada ou erro ao abrir dados.csv!" << endl;
        return;
    }

    // Soma os valores de cada vetor usando recursão e divide pela quantidade de leituras para obter as médias.
    float media_temp = soma_recursiva(temperaturas, n) / n;
    float media_umid = soma_recursiva(umidades, n) / n;
    float media_pressao = soma_recursiva(pressoes, n) / n;

    // Exibe as três médias na tela.
    cout << "===== MEDIA =====" << endl;
    cout << "Media Temperatura: " << media_temp << " graus Celsius" << endl;
    cout << "Media Umidade: " << media_umid << " %" << endl;
    cout << "Media Pressao: " << media_pressao << " atm" << endl;

    // Abre o arquivo medias.txt para salvar os resultados.
    ofstream saida("../medias.txt");

    // Verifica se o arquivo foi aberto corretamente.
    if (!saida.is_open()) {
        cout << "Erro ao criar medias.txt!" << endl;
    } else {
        // Grava as médias no arquivo.
        saida << "Media Temperatura: " << media_temp << " graus Celsius" << endl;
        saida << "Media Umidade: " << media_umid << " %" << endl;
        saida << "Media Pressao: " << media_pressao << " atm" << endl;
        saida.close();
        cout << "Medias salvas em medias.txt!" << endl;
    }

    // Libera a memória dos três vetores.
    delete[] temperaturas;
    delete[] umidades;
    delete[] pressoes;
}

// Busca binária
// Busca binária recursiva (função auxiliar): recebe os limites do intervalo.
int busca_binaria_rec(Leitura* vetor, int ini, int fim, tm alvo) {
    if (ini > fim) return -1;

    int meio = ini + (fim - ini) / 2;
    int comparacao = comparar_datas(vetor[meio].dataHora, alvo);

    if (comparacao == 0) return meio;
    if (comparacao < 0)
        return busca_binaria_rec(vetor, meio + 1, fim, alvo);
    return busca_binaria_rec(vetor, ini, meio - 1, alvo);
}

int busca_binaria(Leitura* vetor, int n, tm alvo) {
    return busca_binaria_rec(vetor, 0, n - 1, alvo);
}


int main() {
    int opcao, controle = 1;
    Leitura leitura;

    // O vetor mantém todas as leituras na memória durante a execução do programa.
    Leitura* vetor;
    int n, capacidade;
    carregar_leituras(vetor, n, capacidade);
    if (n > 0) inserir_leituras(vetor, n); // Mantém o CSV na mesma ordem cronológica do vetor.

    while (controle) {
        cout << endl << endl << "\033[36m===== SEJA BEM VINDO =====\033[0m" << endl << endl;
        cout << "Caso queira ter acesso ao nosso menu, digite 1." << endl;
        cout << "Se deseja encerrar o programa, digite 0." << endl;
        cout << "Digite sua opcao: ";
        cin >> controle;

        if (controle) {
            cout << endl << "\033[33m===== MENU PRINCIPAL =====\033[0m" << endl << endl;
            cout << "1. Inserir Leitura" << endl;
            cout << "2. Exibir Medias" << endl;
            cout << "3. Exibir Leituras" << endl;
            cout << "4. Encontrar leitura atraves de data" << endl;
            cout << "5. Detectar anomalias" << endl;
            cout << "6. Sair" << endl;
            cout << "Digite sua opcao: ";
            cin >> opcao;
            cout << endl;

            switch (opcao) {
            case 1:
                cout << "Informe os dados: ";
                cout << endl << "1. Nome do teste de analise de dados: ";
                cin.ignore();
                getline(cin, leitura.nomeTeste);
                cout << endl << "2. Data e hora (dia mes ano hora): ";
                if (!ler_dataHora(cin, leitura.dataHora)) {
                    cout << "Data invalida!" << endl;
                    break;
                }
                cout << endl << "3. Temperatura (graus Celsius): ";
                cin >> leitura.temp;
                cout << endl << "4. Umidade relativa do ar (porcentagem): ";
                cin >> leitura.umid;
                cout << endl << "5. Pressao (atm): ";
                cin >> leitura.pressao;

                // Acrescenta a leitura ao vetor, redimensionando se necessário.
                if (n == capacidade) {
                    capacidade *= 2;
                    redimensionar(vetor, n, capacidade);
                }
                vetor[n] = leitura;
                n++;

                // A ordenação acontece antes de atualizar o arquivo CSV.
                ordenar_vetor_por_data(vetor, n);
                inserir_leituras(vetor, n);
                cout << endl;
                break;

            case 2:
                calcular_medias();
                cout << endl;
                break;

            case 3:
                cout << "===== LEITURAS =====" << endl;
                exibir_leituras(vetor, n);
                cout << endl;
                break;

            case 4: {
                tm dataBusca{};
                cout << "Digite a data e hora que deseja encontrar (dia mes ano hora): ";

                if (!ler_dataHora(cin, dataBusca)) {
                    cout << "Data invalida!" << endl;
                    break;
                }

                int posicao = busca_binaria(vetor, n, dataBusca);
                cout << endl << "===== RESULTADO =====" << endl;

                if (posicao != -1) {
                    cout << "Leitura encontrada:" << endl;
                    cout << "Nome do teste: " << vetor[posicao].nomeTeste << endl;
                    cout << "Data: " << formatar_data(vetor[posicao].dataHora) << endl;
                    cout << "Temperatura: " << vetor[posicao].temp << " graus Celsius" << endl;
                    cout << "Umidade: " << vetor[posicao].umid << " %" << endl;
                    cout << "Pressao: " << vetor[posicao].pressao << " atm" << endl;
                } else {
                    cout << "Nenhuma leitura encontrada nessa data e hora." << endl;
                }
                break;
            }
            // As chaves permitem que variáveis sejam declaradas dentro do case

            case 5:
                detectar_anomalias(vetor, n);
                cout << endl;
                break;

            case 6:
                cout << "\033[31m===== PROGRAMA ENCERRADO =====\033[0m" << endl << endl << endl;
                controle = 0;
                break;

            default:
                cout << "Opcao invalida!" << endl;
            }
        } else {
            cout << endl << "\033[31m===== PROGRAMA ENCERRADO =====\033[0m" << endl << endl;
        }
    }

    // Libera a memória do vetor dinâmico de structs.
    delete[] vetor;
    return 0;
}
